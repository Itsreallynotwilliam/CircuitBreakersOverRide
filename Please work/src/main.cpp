#include "main.h"
#include "intake.h"
#include "claw.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "robot-config.h"
#include "pneumatics.h"
#include "lift.h"
#include <cstdint>





void on_center_button() {
	static bool pressed = false;
	pressed = !pressed;
	if (pressed) {
		pros::lcd::set_text(2, "I was pressed!");
	} else {
		pros::lcd::clear_line(2);
	}
}

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
// initialize function. Runs on program startup

// void initialize() {
//     pros::lcd::initialize(); // initialize brain screen
//     chassis.calibrate(); // calibrate sensors
//     // print position to brain screen
//     pros::Task screen_task([&]() {
//         while (true) {
//             // print robot location to the brain screen
// 			pros::lcd::print(1, "Rotation Sensor: %i", horizontal_encoder.get_position());

//             pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
//             pros::lcd::print(2, "Y: %f", chassis.getPose().y); // y
//             pros::lcd::print(3, "Theta: %f", chassis.getPose().theta); // heading
//             // delay to save resources
//             pros::delay(20);
//         }
//     });
// }
void initialize() {
    pros::lcd::initialize();

    pros::Task screen_task([]() {
        while (true) {
            lemlib::Pose pose = chassis.getPose();
            pros::lcd::print(1, "X: %.2f  Y: %.2f", pose.x, pose.y);
            pros::lcd::print(2, "Theta: %.2f", pose.theta);
            pros::lcd::print(3, "IMU: %.2f", imu.get_heading()); 
            pros::delay(50);
        }
    });

    pros::lcd::set_text(5, "Calibrating...");
    chassis.calibrate();   // keep the robot completely still here
    pros::lcd::set_text(5, "Calibrated!");

    LeftLiftMotor.set_brake_mode(pros::MotorBrake::hold);
    RightLiftMotor.set_brake_mode(pros::MotorBrake::hold);
}
/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
    // left_motor_group.move(-50);
    // right_motor_group.move(-50);

    // pros::delay(1000);

    // left_motor_group.move(0);
    // right_motor_group.move(0);

    // // Turn 180 degrees
    // left_motor_group.move(-50);
    // right_motor_group.move(50);
    // pros::delay(1300);   // Adjust until the robot turns 180°
    // left_motor_group.move(0);
    // right_motor_group.move(0);

    // // Drive forward again
    // for (int8_t i = 0; i < 2; i++){
    //     left_motor_group.move(-50);
    //     right_motor_group.move(-50);
    //     pros::delay(1100);  // Adjust for how far you want to drive
    //     left_motor_group.move(50);
    //     right_motor_group.move(50);
    //     pros::delay(1000);  // Adjust for how far you want to drive

    // }
    // left_motor_group.move(0);
    // right_motor_group.move(0);



  }
/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */

void opcontrol() {
    const bool clawZeroed = ClawMotor.set_encoder_units(pros::MotorUnits::degrees) == 1 &&
                            ClawMotor.tare_position() == 1;
    // autonomous();
    while (true) {
        // Read joysticks
		// autonomous();
        int forwardSpeed = master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int turnSpeed = master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_X);

        chassis.arcade(forwardSpeed, turnSpeed);
        // Jakes test
        pneumatics_update(master);
       
        lift_movement(master);

        intakein(master);
       
        claw_update(master);


        pros::delay(20);
    }
}

