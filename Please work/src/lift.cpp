#include "lift.h"
#include "pros/abstract_motor.hpp"
#include "pros/misc.h"
#include "robot-config.h"

void lift_movement(pros::Controller& controller) {
    int speed = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_Y);

    if (abs(speed) > 10) {
        LeftLiftMotor.move(-speed);
        RightLiftMotor.move(-speed);
    }
    else {
        LeftLiftMotor.brake();
        RightLiftMotor.brake();
    }
}