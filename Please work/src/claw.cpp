#include "claw.h"
#include "robot-config.h"

void claw_update(pros::Controller& controller) {
    bool up = controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_X);
    bool down = controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B);



    if (up && !down) ClawMotor.move_absolute(50, 60);
    if (down && !up) ClawMotor.move_absolute(-30, 60);

 
}
