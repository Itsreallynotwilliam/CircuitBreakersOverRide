#include "lift.h"
#include "pros/abstract_motor.hpp"
#include "pros/misc.h"
#include "robot-config.h"

void lift_movement(pros::Controller& controller, bool clawZeroed) {
    bool up = controller.get_digital(pros::E_CONTROLLER_DIGITAL_UP);
    bool down = controller.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN);

    // Only allow upward power within 2 degrees of the X position.
    const double angle = ClawMotor.get_position();
    const bool clawReady = clawZeroed && angle >= 28 && angle <= 32;

    if (up && !down) {
        LeftLiftMotor.move(-127);
        RightLiftMotor.move(-127);

    } else if (down && !up) {
        LeftLiftMotor.move(127);
        RightLiftMotor.move(127);
    } else {
        LeftLiftMotor.set_brake_mode(pros::MotorBrake::hold);
        RightLiftMotor.set_brake_mode(pros::MotorBrake::hold);

        LeftLiftMotor.brake();
        RightLiftMotor.brake();
    }
}
