#include "intake.h"
#include "pros/misc.h"
#include "robot-config.h"

void intakein(pros::Controller& controller) {
    bool in = controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2);
    bool out = controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1);

    if (in && !out) {
        IntakeMotor.move(127);
    } else if (out && !in) {
        IntakeMotor.move(-127);
    } else {
        IntakeMotor.move(0);
    }
}
