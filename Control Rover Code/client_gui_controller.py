import pygame
import json
from client import *


def gui_setup():
    """
    create pygame window and set 400px as its length and width
    initialize the window and the joystick for the controller's input
    """
    screen = pygame.display.set_mode((400, 400))
    pygame.display.set_caption("Client Window")
    pygame.init()
    pygame.joystick.init()


def determine_arm_and_wheel_commands(input_controls):
    """
    This function take in the input_controls Dict and determines if the input is for the arm or for the wheels

    Args:
        input_controls (Dict): dictionary that hold values for all controls used by the controller

    Returns:
        tuple: has two boolean values first one is true if the inputs from the controller are for the wheels, second one is true if the inputs from the controller is for the arm


    The input_controls format is as follows:
        input_controls = {

        # these are buttons so their values are either on or off (bool states)
        "cross_state": joystick.get_button(controller_mapping["cross"]),
        "square_state": joystick.get_button(controller_mapping["square"]),
        "circle_state": joystick.get_button(controller_mapping["circle"]),
        "triangle_state": joystick.get_button(controller_mapping["triangle"]),
        "d_pad_up_state": joystick.get_button(controller_mapping["dpad_up"]),
        "d_pad_down_state": joystick.get_button(controller_mapping["dpad_down"]),
        "d_pad_left_state": joystick.get_button(controller_mapping["dpad_left"]),
        "d_pad_right_state": joystick.get_button(controller_mapping["dpad_right"]),
        "r1_analog": joystick.get_button(controller_mapping["R1"]),
        "l1_analog": joystick.get_button(controller_mapping["L1"]),

        # these are triggers do their value can be analog signals
        "r2_analog": joystick.get_axis(controller_mapping["R2"]),
        "l2_analog": joystick.get_axis(controller_mapping["L2"]),

        # L3 joysticks
        "l3_x_analog": joystick.get_axis(controller_mapping["L3_x"]),
        "l3_y_analog": joystick.get_axis(controller_mapping["L3_y"]),
    }

    """

    # this compares the position of the joystick to the threshold for the controller to detect an input and if it is higher then the flag is set as true
    send_arm_command  = abs(input_controls["l3_x_analog"]) > X_AXIS_THRESHOLD or abs(input_controls["l3_y_analog"]) > Y_AXIS_THRESHOLD

    # this checks if any value in the dictionary is true (not 0 for buttons and not -1.o for analog signals)
    # except for the value of the joystick, and if one exits then the flag is set as true
    send_wheels_command = any((key != "l3_x_analog" and key != "l3_y_analog" and abs(round(value,1))>0.1 and value != -1.0) for key, value in input_controls.items())
    return send_wheels_command, send_arm_command


def gui_loop(client_socket):
    """
    This function:
        1. checks for the controller input and determines which
        2. if there is an input, it determines for which mechanism it is for by calling the determine_arm_and_wheel_commands() function
        3. it then parses the input to get the pwm signals
        4. it sends and print to the console the command
    Args:
        client_socket (Socket Object): The socket object to handle communication with the server
    """

    # clock for game frame rate
    clock = pygame.time.Clock()
    FPS = 60

    # list to hold the controller object
    joysticks = []

    # while true loop to keep on running and getting the new events
    running = True
    while running:
        clock.tick(FPS)

        # to get access to the controllers in the joysticks list (there should be only one)
        for joystick in joysticks:

            input_controls = {
                # these are buttons so their values are either on or off (bool states)
                "cross_state": joystick.get_button(controller_mapping["cross"]),
                "square_state": joystick.get_button(controller_mapping["square"]),
                "circle_state": joystick.get_button(controller_mapping["circle"]),
                "triangle_state": joystick.get_button(controller_mapping["triangle"]),
                "d_pad_up_state": joystick.get_button(controller_mapping["dpad_up"]),
                "d_pad_down_state": joystick.get_button(controller_mapping["dpad_down"]),
                "d_pad_left_state": joystick.get_button(controller_mapping["dpad_left"]),
                "d_pad_right_state": joystick.get_button(controller_mapping["dpad_right"]),
                "r1_analog": joystick.get_button(controller_mapping["R1"]),
                "l1_analog": joystick.get_button(controller_mapping["L1"]),
                # these are triggers do their value can be analog signals
                "r2_analog": joystick.get_axis(controller_mapping["R2"])+1,
                "l2_analog": joystick.get_axis(controller_mapping["L2"])+1,
                # L3 joysticks
                "l3_x_analog": joystick.get_axis(controller_mapping["L3_x"]),
                "l3_y_analog": joystick.get_axis(controller_mapping["L3_y"]),
            }
            
            send_wheels_command = input_controls['r2_analog'] > 0 or input_controls['l2_analog'] > 0 
            # , send_arm_command = determine_arm_and_wheel_commands(input_controls)
            try:
                if send_wheels_command:
                    wheel_values = map_x_and_y_analog_to_PWM_wheels(input_controls)
                    # print(wheel_values)
                    send(client_socket ,json.dumps(wheel_values | {"to":"rover", "type" : 'driving_commands'}))
                else:
                    stop= {"front_right_motor": {"speed": 0,"direction": 0},
                        "front_left_motor": {"speed": 0,"direction": 0},
                        "back_right_motor": {"speed": 0,"direction": 0},
                        "back_left_motor": {"speed": 0,"direction": 0}, 
                        "to":"rover", "type" : 'driving_commands'
                        }
                    send(client_socket, json.dumps(stop))
            except: pass
            # if send_arm_command:
                # arm_values = map_to_PWM_arms(input_controls)
                # # send(arm_values, client_socket, "arms")

        for event in pygame.event.get():

            # to detect the controller
            if event.type == pygame.JOYDEVICEADDED:
                joy = pygame.joystick.Joystick(event.device_index)
                joysticks.append(joy)
            if event.type == pygame.QUIT:
                running = False
