#include "robot-config.h"
#include "main.h"
#include "pros/abstract_motor.hpp"
// left motor group
pros::MotorGroup left_motor_group({-4, -20}, pros::MotorGears::blue);
// right motor group
pros::MotorGroup right_motor_group({5, 6}, pros::MotorGears::blue);

//controller 
pros::Controller master(pros::E_CONTROLLER_MASTER);

pros::Motor IntakeMotor(11,pros::MotorGears::green);

pros::Motor ClawMotor(13, pros::MotorGears::rpm_200); // 5.5 W wrist motor, fixed gearing


pros::Motor RightLiftMotor(1,pros::MotorGears::green);
pros::Motor LeftLiftMotor(-12,pros::MotorGears::green);



//Pneumatics
pros::adi::Pneumatics claw('A',true);
pros::adi::Pneumatics long_claw('H',true);

// drivetrain settings
lemlib::Drivetrain drivetrain(&left_motor_group, // left motor group
                              &right_motor_group, // right motor group
                              12, // 10 inch track width
                              lemlib::Omniwheel::NEW_325, // using new 4" omnis
                              360, // drivetrain rpm is 360
                              2 // horizontal drift is 2 (for now)
);

// imu
pros::Imu imu(7);
// horizontal tracking wheel encoder
pros::Rotation horizontal_encoder(-13); //todo
pros::Rotation vertical_encoder(14); //todo

// vertical tracking wheel encoder
// horizontal tracking wheel
lemlib::TrackingWheel horizontal_tracking_wheel(&horizontal_encoder, lemlib::Omniwheel::NEW_2, 0);
// vertical tracking wheel
lemlib::TrackingWheel vertical_tracking_wheel(&vertical_encoder, lemlib::Omniwheel::NEW_2, -4.75);

// odometry settings
lemlib::OdomSensors sensors(&vertical_tracking_wheel, // vertical tracking wheel 1, set to null
                            nullptr, // vertical tracking wheel 2, set to nullptr as we are using IMEs
                            &horizontal_tracking_wheel, // horizontal tracking wheel 1
                            nullptr, // horizontal tracking wheel 2, set to nullptr as we don't have a second one
                            &imu // inertial sensor
);

// lateral PID controller
lemlib::ControllerSettings lateral_controller(20, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              40, // derivative gain (kD)
                                              0, // anti windup
                                              0, // small error range, in inches
                                              0, // small error range timeout, in milliseconds
                                              0, // large error range, in inches
                                              0, // large error range timeout, in milliseconds
                                              0 // maximum acceleration (slew)
);
// angular PID controller
lemlib::ControllerSettings angular_controller(0, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              0, // derivative gain (kD)
                                              0, // anti windup
                                              0, // small error range, in inches
                                              0, // small error range timeout, in milliseconds
                                              0, // large error range, in inches
                                              0, // large error range timeout, in milliseconds
                                              0 // maximum acceleration (slew)
);

// create the chassis
lemlib::Chassis chassis(drivetrain, // drivetrain settings
                        lateral_controller, // lateral PID settings
                        angular_controller, // angular PID settings
                        sensors // odometry sensors
);

