from math import sqrt
from socket import socket, gethostname, gethostbyname, AF_INET, SOCK_STREAM

from program_info_manager import *

import websockets

def connect():
    uri = "ws://localhost:443"  # Use ws:// for non-secure WebSockets, wss:// for secure WebSockets
    with websockets.connect(uri) as websocket:
        websocket.send('{"status":"connected", "type":"controller"}')
        response = websocket.recv()
        print("Received:", response)
    return websocket

def connect_to_server():
    """
    This function creates a client and connects to the server created by the server.py

    Returns:
        Client Object: Client Object that is connected to the server
    """
    port = 443
    # host = gethostbyname(gethostname())
    # print(host)
    host = "localhost"
    client_socket = socket(AF_INET, SOCK_STREAM)
    client_socket.connect((host, port))
    client_socket.send('{"status":"connected", "type":"controller"}'.encode("utf-8"))
    return client_socket


def send(client_socket, message):
    """
    This function sends a message to the server and prints it to the console

    Args:
        message (str): message to send to the server
        client_socket: Client Object that is connected to the server
    """

    # message = message_constructor(list_of_values, target)

    # print(message)
    client_socket.send(message)


def message_constructor(list_of_values, target):
    if target == "arms":
        prefix = "A_"
    if target == "wheels":
        prefix = "D_"

    message = prefix + "_".join([str(value) for value in list_of_values])
    return message


def map_analog_joy_stick_to_pwm(analog_value):
    """
    This function maps the analog input of the controller to a pwm signal
    Analog values are between -1 and 1(including floats), while the pwm signal should be between 0 and 255 (only integers)
    The joystick needs a different mapping than the R2 and L2 buttons, because the joystick is 0 when neutral -1 when it moves up and 1 when it moves down
    This means that if it is mapped as is the y axis will be inverted, each part {-1, 0} and {0, 1} should be mapped separately such that {-1, 0} maps to {0, 127}
    and {0, 1} maps to {128, 255}
    The mapping formula is
    (analog_value - min_from) * (max_to - min_to) / (max_from - min_from) + min_to

    Args:
        analog_value (float): analog input from the joystick

    Returns:
        Int: equivalent PWM signal from the joystick's analog signal
    """

    if analog_value > 0:
        pwm_val = analog_value * 225
        direction = 0
    elif analog_value < 0:
        pwm_val = -analog_value * 255
        direction = 1

    else:
        pwm_val = 0

    # int is used to floor and also convert the number to int
    return int(pwm_val), direction

def map_to_255(x):
    """
    Maps a value from the range [0, 2] to [0, 255].

    :param x: Input value in the range [0, 2].
    :return: Mapped value in the range [0, 255].
    """
    return int((x / 2) * 255)  # Scale to [0,255]

def map_motor_speed(x, motor_speed):
    """
    Maps PS5 L3 stick input (-1 to 1) to motor speed (0 to 255), but only when x > 0.

    :param x: L3 stick value in range [-1, 1]
    :return: Motor speed in range [0, 255] (only when x > 0)
    """
    return int(x * motor_speed) if x > 0 else 0

def map_x_and_y_analog_to_PWM_wheels(input_controls):
    """
    This function maps the joystick movement to pwm signals that control the wheels

    Args:
        x_axis_of_left_joystick (float): x_axis of the left joystick on the controller
        y_axis_of_left_joystick (float): x_axis of the left joystick on the controller

    Returns:
        List: a list of the pwm signals where the values are "rightWheel1, rightWheel2, rightWheel3, leftWheel1, leftWheel2, leftWheel3" respectively
    """
    """
    0.75 is used as the direction threshold here since this allows the user to use the top 25% of the joystick to move forward, this makes it feel like a normal video game
    and makes the experience better
    """ 
    r2_button_value = round(input_controls["r2_analog"],2)
    l2_button_value = round(input_controls["l2_analog"],2)
    
    final_speed_right = 0
    final_speed_left = 0

    r2_pwm_value = map_to_255(r2_button_value)
    l2_pwm_value = map_to_255(l2_button_value)
    if r2_pwm_value > 0 and l2_pwm_value >0:
        final_speed_right = 0
        final_speed_left = 0
        direction_right = direction_left = 1
    elif r2_pwm_value:
        final_speed_right = r2_pwm_value
        final_speed_left = r2_pwm_value
        direction_right = direction_left = 1
    elif l2_pwm_value:
        final_speed_right = l2_pwm_value
        final_speed_left = l2_pwm_value
        direction_right = direction_left = 0
        
        
    
    
    
    left_button=input_controls["d_pad_left_state"]
    right_button=input_controls["d_pad_right_state"]
    
    if right_button:
        final_speed_left = 66
    elif left_button:
        final_speed_right = 66
        
    # # this means that the joystick is past the x axis threshold so it it pointing right, so move the left wheels
    # if x_axis_of_left_joystick > 0.5:

    #     # negative value is passed to make the left wheels move clockwise and thus turning left
    #     pwm_left, direction_left = map_analog_joy_stick_to_pwm(-x_axis_of_left_joystick)

    #     # slow down the right wheels to quarter speed such that the wheels aren't still but they would help in turing the rover
    #     # the reason, it is still clockwise is the motors might become damaged if it goes from full speed in 1 direction to another
    #     pwm_right = 112
    #     direction_right = int(not direction_left)

    # # this means that the joystick is past the x axis threshold so it it pointing left, so move the right wheels
    # elif x_axis_of_left_joystick < -0.75:

    #     pwm_right, direction_right = map_analog_joy_stick_to_pwm(x_axis_of_left_joystick)

    #     # slow down the right wheels to quarter speed such that the wheels aren't still but they would help in turing the rover
    #     # the reason, it is still clockwise is the motors might become damaged if it goes from full speed in 1 direction to another
    #     pwm_left = 112
    #     direction_left = int(not direction_right)
        

    # # go straight
    # else:
    #     pwm, direction = map_analog_joy_stick_to_pwm(y_axis_of_left_joystick)
    #     pwm_right = pwm_left = pwm
    #     direction_right = direction_left = direction
    
    driving_commands = {
        "front_right_motor": {
            "speed": final_speed_right,
            "direction": direction_right,
        },
        "front_left_motor": {
            "speed": final_speed_left,
            "direction": direction_left,
        },
        "back_right_motor": {
            "speed": final_speed_left,
            "direction": direction_right,
        },
        "back_left_motor": { # this is actually back right, issue in the firmware 
            "speed": final_speed_right,
            "direction": direction_left,
        }
    }
    
    
        
    return driving_commands


def map_r2_l2_analog_to_pwm(analog_value, trigger):
    """
    This function maps the analog input of the controller to a pwm signal
    Analog values are between -1 and 1(including floats), while the pwm signal should be between 0 and 255 (only integers)
    The R2 L2 triggers need a different mapping than the joystick, because when the triggers are neutral the value is -1 and when it is pressed, it increases to 1
    Since R2 raises the gantry up and L2 lowers it down, different mapping is needed, such that R2 maps {-1, 1} to {128, 255} and L2 maps {-1, 1} to {0, 127}
    The mapping formula is
    (analog_value - min_from) * (max_to - min_to) / (max_from - min_from) + min_to


    Args:
        analog_value (float): analog value from the R2/L2 triggers
        trigger (str): which trigger is being used

    Returns:
        Int: equivalent PWM signal from the trigger's analog signal
    """

    if trigger == "R2":
        pwm_val = ((analog_value + 1) * 127) / 2 + 128
    elif trigger == "L2":
        pwm_val = (analog_value + 1) * 127 / 2

    # int is used to floor and also convert the number to int
    return int(pwm_val)


def map_to_PWM_arms(input_controls):
    """
    This function maps the controls to the other motors in the rover, most of the controls are buttons so it is either on or off (255/127 or 0)
    Except the gantry which is mapped to the R2 and L2 trigger and these have an analog signal

    The Controls are as follows:
        wrist_right:
            circle: rotates wrist_right clockwise
            square: rotates wrist_right anticlockwise
        wrist_left:
            d-pad right: rotates wrist_left clockwise
            d-pad left: rotates wrist_left anticlockwise
        claw:
            X: opens claw
            triangle: closes claw
        elbow:
            d-pad up: moves elbow up
            d-pad down: moves elbow down
        gantry:
            r2: moves gantry up
            l2: moves gantry down
        shoulder:
            r1: rotates shoulder clockwise
            l1: rotates shoulder clockwise

    Args:
        input_controls (Dict): dictionary that hold values for all controls used by the controller

    Returns:
        List: a list of the pwm signals where the values are "elbow, wristright, wristleft, claw_gantry, shoulder”" respectively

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
        "L3_x_analog": joystick.get_axis(controller_mapping["L3_x"]),
        "L3_y_analog": joystick.get_axis(controller_mapping["L3_y"]),
    }

    """

    """ 
    if the clockwise/open button is pressed 
        then the value is 255 to move clockwise
    if the anticlockwise/close button is pressed then
        then the value is 127 to move anticlockwise
    if neither are pressed 
        then the value is 0 to stay still
    """
    pwm_wrist_right = 255 if input_controls["circle_state"] else (127 if input_controls["square_state"] else 0)

    pwm_wrist_left = 255 if input_controls["d_pad_right_state"] else (127 if input_controls["d_pad_left_state"] else 0)

    pwm_claw = 255 if input_controls["cross_state"] else (127 if input_controls["triangle_state"] else 0)

    pwm_shoulder = 255 if input_controls["r1_analog"] else (127 if input_controls["l1_analog"] else 0)

    pwm_elbow = 255 if input_controls["d_pad_up_state"] else (127 if input_controls["d_pad_down_state"] else 0)

    """
    map the input of L2 if L2 is not pressed (its signal is not -1.0)
    map the input of R2 if R2 is not pressed (its signal is not -1.0)
    else then the value is 0 so it does not move
    """
    pwm_gantry = (
        map_r2_l2_analog_to_pwm(input_controls["l2_analog"], "L2")
        if input_controls["l2_analog"] != -1.0
        else (map_r2_l2_analog_to_pwm(input_controls["r2_analog"], "R2") if input_controls["r2_analog"] != -1.0 else 0)
    )

    return [pwm_elbow, pwm_wrist_right, pwm_wrist_left, pwm_claw, pwm_gantry, pwm_shoulder]
