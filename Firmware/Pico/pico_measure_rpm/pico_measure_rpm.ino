/*
NOTE: there is 2 encoders per motor however i am only using one per motor, i aint writing allat 
Author: the goated glorious king gxharye
*/
#define FRONT_RIGHT_WHEEL 6  // GPIO 6 but actually its pin 9
#define FRONT_LEFT_WHEEL 7   // GPIO 7 but actually its pin 10
#define BACK_RIGHT_WHEEL 8   // GPIO 8 but actually its pin 11
#define BACK_LEFT_WHEEL 9    // GPIO 9 but actually its pin 12

#define TEENSY_INTERRUPT_REQUEST 17  // GPIO 10 but actually its pin 22
#define CLOCK_TO_TEENSY 18 // GPIO 18 but actually its pin 24

#define UART_TX 16  // TX on GP4
#define UART_RX 17 // RX on GP5
/*
index 0 is front right wheel count
index 1 is front left wheel count
index 2 is back right wheel count
index 3 is back left wheel count
*/
#define NUMBER_OF_MOTORS 4

#define FRONT_RIGHT_WHEEL_INDEX 0
#define FRONT_LEFT_WHEEL_INDEX 1
#define BACK_RIGHT_WHEEL_INDEX 2
#define BACK_LEFT_WHEEL_INDEX 3

volatile int wheels_count[NUMBER_OF_MOTORS];

uint32_t time_between_two_consecutive_teensy_interrupts;
volatile uint32_t previous_teensy_interrupt_time = 0;
volatile uint32_t teensy_interrupt_interval = 0;

// system clock variables, only used while testing without master
uint32_t timer = millis();
bool system_clock = true;
bool led_status = true; // this tells us the pico is alive
/*
The encoder has 11 lines, the reduction ratio of the motor is 1:30 therefore the
Number of counts we should get from 1 revolution of a wheel is 330
Note: the documetation says the reduction ratio of the motor is 1:42 but i
counted 1:30 and when i measured the number of counts per revolution i got 330,
so im going with my measurements
*/
int const number_of_counts_per_revolution = 330;

// according to the documentation the tires are 8 cm in diameter meaning 0.08  meters
int const tire_diameter = 0.08;

void generate_clock(){
    if (system_clock){
      digitalWrite(CLOCK_TO_TEENSY, HIGH);
    }
    else{
      digitalWrite(CLOCK_TO_TEENSY, LOW);
    }
    system_clock = !system_clock;
}

void front_right_wheel_ISR() { wheels_count[FRONT_RIGHT_WHEEL_INDEX] += 1; }
void front_left_wheel_ISR() { wheels_count[FRONT_LEFT_WHEEL_INDEX] += 1; }
void back_right_wheel_ISR() { wheels_count[BACK_RIGHT_WHEEL_INDEX] += 1; }
void back_left_wheel_ISR() { wheels_count[BACK_LEFT_WHEEL_INDEX] += 1; }

void send_rpm_data_to_teensy() {
    // write signal here
    String output_values = "";
    float speed;
    float average_rpm = 0;
    float RPM_wheels[NUMBER_OF_MOTORS];
    uint32_t current_interrupt_time = millis();

    teensy_interrupt_interval = current_interrupt_time - previous_teensy_interrupt_time;
    previous_teensy_interrupt_time = current_interrupt_time;

    for (int i = 0; i < NUMBER_OF_MOTORS; i++) {
        // x60 is to convert from revolutions per second to revolutions per
        // minute
        RPM_wheels[i] =60 * (wheels_count[i] / number_of_counts_per_revolution) / (teensy_interrupt_interval / 1000);
        average_rpm += RPM_wheels[i];
    }
    average_rpm /= NUMBER_OF_MOTORS;
    speed = average_rpm * tire_diameter / 60;

    for (int i = 0; i < NUMBER_OF_MOTORS; i++) {
        output_values += String(RPM_wheels[i]) + ", ";
    }
    output_values += String(average_rpm) + ", " + String(speed);
    Serial.println(output_values);
    Serial1.print(output_values+"|");
    generate_clock();

    for (int i = 0; i < NUMBER_OF_MOTORS; i++) {
      wheels_count[i] = 0;
    }
}

void setup() {
    Serial.begin(115200);

    Serial1.setTX(UART_TX); // Set TX pin
    Serial1.setRX(UART_RX); // Set RX pin
    Serial1.begin(115200);    // UART1 at 9600 baud


    pinMode(CLOCK_TO_TEENSY, OUTPUT);
    pinMode(LED_BUILTIN, OUTPUT);

    attachInterrupt(digitalPinToInterrupt(FRONT_RIGHT_WHEEL), front_right_wheel_ISR, RISING);
    attachInterrupt(digitalPinToInterrupt(FRONT_LEFT_WHEEL), front_left_wheel_ISR, RISING);
    attachInterrupt(digitalPinToInterrupt(BACK_RIGHT_WHEEL), back_right_wheel_ISR, RISING);
    attachInterrupt(digitalPinToInterrupt(BACK_LEFT_WHEEL), back_left_wheel_ISR, RISING);
    attachInterrupt(digitalPinToInterrupt(TEENSY_INTERRUPT_REQUEST), send_rpm_data_to_teensy, CHANGE);
}

void loop() {
    if (millis() - timer > 1000) {
    timer = millis(); 
    digitalWrite(LED_BUILTIN, led_status);
    led_status = !led_status;
  }
}

