#include "main.h"
#include "lemlib/api.hpp"
#include <cmath>

#pragma region setup

// Defining ports
// am short
pros::Controller master(pros::E_CONTROLLER_MASTER);
pros::MotorGroup right_mg({10, 2, 8}, pros::MotorGearset::blue); //ports of the right side, blue cartridges
pros::MotorGroup left_mg({-20, -14, -17}, pros::MotorGearset::blue); //negative means it spins the other way.

pros:: MotorGroup toggles({12,-13}, pros::MotorGearset::green);
// port 15, 16 = bad
// port 5 and 6 are bad?!
// port 9 bad??
// need to update the colours
pros::Distance clawsensor(18);

pros::Rotation spinny(16); //odom wheel port

pros::adi::DigitalOut piston('A'); //piston port

pros::Motor rightliftmotor(-1, pros::MotorGearset::red); // red
pros::Motor lefttliftmotor(15, pros::MotorGearset::red); //red


// Configure drivetrain - we will need to calibrate this
lemlib::Drivetrain drivetrain(&left_mg,
                              &right_mg,
                              11.75, // track width(inches)
                              lemlib::Omniwheel::NEW_325, // using new 3.25" omniwheels
                              360, // drivetrain rpm
                              2 // horizontal drift
);

pros::Imu imu(4); //IMU port (inertial sensor)

pros::Rotation odom(-11); //odom wheel port
// pros::Rotation liftrotationsensor(4); //rotation sensor
lemlib::TrackingWheel vertical_tracking_wheel(&odom, lemlib::Omniwheel::NEW_2, 0.0, 1); //new_2 omniwheel used for odom I think
lemlib::OdomSensors sensors(&vertical_tracking_wheel, // vertical tracking wheel 1
                            nullptr, // vertical tracking wheel 2 (we don't have one)
                            nullptr ,// horizontal tracking wheel 1 (we don't have one)
                            nullptr, // horizontal tracking wheel 2 (we don't have one)
                            &imu // inertial sensor
);

//calibrate this
// I guestimate pid 
lemlib::ControllerSettings lateral_controller(7, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              1, // derivative gain (kD)
                                              3, // anti windup
                                              1, // small error range (inches)
                                              100, // small error range timeout (milliseconds)
                                              3, // large error range (inches)
                                              500, // large error range timeout (milliseconds)
                                              20 // maximum acceleration (slew)
);

lemlib::ControllerSettings angular_controller(3, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              10, // derivative gain (kD)
                                              3, // anti windup
                                              1, // small error range (inches)
                                              100, // small error range timeout (milliseconds)
                                              3, // large error range (inches)
                                              500, // large error range timeout (milliseconds)
                                              0 // maximum acceleration (slew)
);

lemlib::Chassis chassis(drivetrain, // drivetrain settings
                        lateral_controller, // lateral PID settings
                        angular_controller, // angular PID settings
                        sensors // odometry sensors
);


#pragma endregion setup


void initialize() {
    pros::lcd::initialize();
    pros::lcd::print(0, "19109G");
    right_mg.set_brake_mode_all(pros::E_MOTOR_BRAKE_BRAKE);
    left_mg.set_brake_mode_all(pros::E_MOTOR_BRAKE_BRAKE);
    rightliftmotor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    lefttliftmotor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

    piston.set_value(true);
    // rightliftmotor.set_zero_position();
    // lefttliftmotor.set_zero_position();
    imu.reset();

    while(imu.is_calibrating()){
        pros::delay(10);
    }
    toggles.set_zero_position_all(0);
    rightliftmotor.set_zero_position(0);
    lefttliftmotor.set_zero_position(0);
    chassis.calibrate(); 
    chassis.setPose(0, 0, 0);
    // while (true) {
    //     lemlib::Pose pose = chassis.getPose(); // get the current position of the robot
    //     pros::lcd::print(0, "x: %f", pose.x); // print the x position
    //     pros::lcd::print(1, "y: %f", pose.y); // print the y position
    //     pros::lcd::print(2, "heading: %f", pose.theta); // print the heading
    //     pros::delay(10);

    // }
    pros::delay(10);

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


#pragma region setup functions

void openclaw(){
    piston.set_value(false);
}
void closeclaw(){
    piston.set_value(true);
}
void toggleforward() {
    toggles.move(127);
    pros::delay(500); //adjust
    toggles.move_velocity(0);     
}
void toggleback() {
    toggles.move(-127);
    pros::delay(500);
    toggles.move_velocity(0);     
}

void liftrise(int time_in_milliseconds) {
    rightliftmotor.move(100);
    lefttliftmotor.move(100);
    pros::delay(time_in_milliseconds);
    rightliftmotor.move_velocity(0);
    lefttliftmotor.move_velocity(0);     
}
void liftlower(int time_in_milliseconds) {
    rightliftmotor.move(-100);
    lefttliftmotor.move(-100);
    pros::delay(time_in_milliseconds);
    rightliftmotor.move_velocity(0);
    lefttliftmotor.move_velocity(0);     
}
void liftup() {
    rightliftmotor.move(100);
    lefttliftmotor.move(100);
    pros::delay(300);
    rightliftmotor.move_velocity(0);
    lefttliftmotor.move_velocity(0); 
}
void liftdown() {
    rightliftmotor.move(-67 * 0.67);
    lefttliftmotor.move(-67 * 0.67);
    pros::delay(180);
    rightliftmotor.move_velocity(0);
    lefttliftmotor.move_velocity(0); 
}

void turntoheading(int direction_in_degrees, int time_in_milliseconds) {
    chassis.turnToHeading(direction_in_degrees, time_in_milliseconds); 
}
void movetopoint(int x_in_inches, int y_in_inches, int time_in_milliseconds) {
    chassis.moveToPoint(x_in_inches, y_in_inches, time_in_milliseconds);
}
void wait(int time_in_milliseconds) {
    pros::delay(time_in_milliseconds);
}

void movemotor(int voltage, int time_in_milliseconds) {
    wait(time_in_milliseconds);
}
void retractpiston(pros::ADIDigitalOut piston) {
    piston.set_value(false);
}
void extendpiston(pros::ADIDigitalOut piston) {
    piston.set_value(true);
}

void firstheight(){
    // guestimation
    //rightliftmotor.move(100); //100
    //lefttliftmotor.move(100);
    rightliftmotor.move_velocity(50);
    lefttliftmotor.move_velocity(50); 
    pros::delay(600);
    rightliftmotor.move_velocity(0);
    lefttliftmotor.move_velocity(0); 
}
void firstscoreheight(){
    // guestimation
    //rightliftmotor.move(-40);
    //lefttliftmotor.move(-40);
    rightliftmotor.move_velocity(-50);
    lefttliftmotor.move_velocity(-50); 
    pros::delay(350); //was 330
    rightliftmotor.move_velocity(0);
    lefttliftmotor.move_velocity(0); 
}

#pragma endregion functions

// might need to swap pistons ,n ot sure
void spintesty(){
    toggles.move_relative(1800, 127); // Moves 100 units forward
    pros::delay(2000);
    // while (!((toggles.get_position() < 105.0) && (toggles.get_position() > 95.0))) {
    //     // Continue running this loop as long as the motor is not within +-5 units of its goal
    //     pros::delay(2);
    // }
}

void liftrel_attempt(int unit_amount,int delay_inms){
    rightliftmotor.move_relative(unit_amount, 100);
    lefttliftmotor.move_relative(unit_amount, 100); 
    pros::delay(delay_inms);
    rightliftmotor.move_velocity(0);
    lefttliftmotor.move_velocity(0); 
}

void rel_liftup(){
    // lifts to the correct height for auton
    int amount_to_lift = 900;
    int amount_to_delay = 1000;
    rightliftmotor.move_relative(amount_to_lift, 100);
    lefttliftmotor.move_relative(amount_to_lift, 100); 
    pros::delay(amount_to_delay);
    rightliftmotor.move_velocity(0);
    lefttliftmotor.move_velocity(0); 
}

void rel_liftdown(){
    // lift goes down for scoring
    // change vluaes as needed
    int amount_to_lift = 900;
    int amount_to_delay = 1000;
    rightliftmotor.move_relative(amount_to_lift, 50); //NOTE HOW IT'S SLOWER!
    lefttliftmotor.move_relative(amount_to_lift, 50); 
    pros::delay(amount_to_delay);
    rightliftmotor.move_velocity(0);
    lefttliftmotor.move_velocity(0); 
}

void tests() {
    chassis.setPose(0, 0, 0);

    openclaw();
    wait(1000);
    closeclaw();
    wait(1000);

    toggleforward();
    wait(1000);
    toggleback();
    wait(1000);

    liftrise(1000);
    wait(1000);
    liftlower(1000);
    wait(1000);

    turntoheading(90, 1000);
    wait(1000);
    movetopoint(24, 0, 1000);
    wait(1000);

}
void tests2() {
    chassis.setPose(60, 0, 0);
    movetopoint(60, 60, 3000);
}

void autontemplate() {
    /*
    any comments you have. you can have more than 2 steps

    0. starting position (x, y)
    1. step 1 (x, y)
    2. step 2 (x, y)
    */

    #pragma region 0. starting position
    //setup
    #pragma endregion 0. starting position
    
	#pragma region 1. description - (x, y, direction) - 0 seconds elapsed - state of pistons
	//whatever you need here
    #pragma endregion 1. description - (x, y, direction) - 0 seconds elapsed - state of pistons
    
	/*
	final:
	position: (x, y, direction)
	time: 35 seconds elapsed
	hood UP matchload UP
	*/

}

void autonskillsreal() {
    /*
    any comments you have. you can have more than 2 steps

    0. starting position (x, y)
    1. step 1 (x, y)
    2. step 2 (x, y)
    */

    #pragma region 0. starting position
    closeclaw();
	chassis.setPose(60, 0, 0); //start at (60, 0)
    #pragma endregion 0. starting position
    
	#pragma region 1. toggle - (60, 0, 0) - 0 seconds elapsed - claw closed
	toggleforward(); //this might not work
    movetopoint(60, 60, 3000);
    #pragma endregion 1. toggle - (60, 0, 0) - 0 seconds elapsed - claw closed
    
	#pragma region 2. load - (60, 60, 0) - 3.5 seconds elapsed - claw closed
	openclaw();
    turntoheading(90, 1000);
    chassis.moveToPoint(67, 60, 3000,{.maxSpeed = 67}); //adjust hahaha 676767
    closeclaw(); //adjust

    chassis.moveToPoint(60, 60, 3000,{.forwards = false});

    turntoheading(180, 1000);
    chassis.setPose(60, 60, 0);
    movetopoint(60, 24, 3000);
    #pragma endregion 2. load - (60, 60, 0) - 3.5 seconds elapsed - claw closed
    
    #pragma region 3. score - (60, 24, 180) - 5.5 seconds elapsed - claw closed
    liftup();
    turntoheading(270, 1000);
    movetopoint(55, 24, 3000); //adjust

    wait(2000);

    liftdown();
    openclaw();
    #pragma endregion 3. score - (60, 24, 180) - 5.5 seconds elapsed - claw closed

    #pragma region 4. gopark1 - (55, 24, 180) - 10.1 seconds elapsed - claw open
    turntoheading(180, 1000);
    movetopoint(55, 0, 3000); //adjust
    #pragma endregion 4. gopark1 - (55, 24, 180) - 10.1 seconds elapsed - claw open

    #pragma region 4. gopark2 - (55, 0, 180) - 14.1 seconds elapsed - claw open
    turntoheading(270, 1000);
    movetopoint(6, 0, 3000); //adjust
    turntoheading(315, 1000);
    #pragma endregion 4. gopark2 - (55, 0, 180) - 14.1 seconds elapsed - claw open

	/*
	final:
	position: (6, 0, 315)
	time: 19 seconds elapsed
	claw open
	*/

}


// if left = 1, normal, else, left = -1
void autonright(int left){  
    // works????
    chassis.setPose(-60,0,270);
    //toggles.move(127);
    //pros::delay(500);
    //toggles.move(0);
    firstheight();
    chassis.moveToPoint(-58,0,270,{.forwards=false});
    pros::delay(500);
    spintesty();

    // chassis.turnToHeading(90, 1500);
    // pros::delay(2000);
    // chassis.moveToPoint(-61,0,2000,{.minSpeed=80});
    // chassis.moveToPoint(-48,0,1500,{.forwards=false});
    // pros::delay(300);
    // chassis.moveToPoint(-61,0,2000,{.minSpeed=80});
    // chassis.moveToPoint(-48,0,1500,{.forwards=false});
    // pros::delay(300);
    // // pushes toggles again
    // chassis.moveToPoint(-64,0,1000,{.minSpeed=80});
    chassis.moveToPoint(-49,0,2000,{.forwards=false});
    //FIX chassis.turnToHeading(270 - left*90,1200,{.maxSpeed=30});
    chassis.turnToHeading(180,2000,{.maxSpeed=30});
    //firstheight();
    pros::delay(1500);
    chassis.moveToPoint(-49,-24,3000,{.maxSpeed = 30});
    //firstheight();
    pros::delay(2000);
    pros::delay(180);
    chassis.setPose(-48,-18,270);
    chassis.moveToPoint(-48,-16,3000,{.maxSpeed = 70});
    pros::delay(500);
    firstscoreheight();
    pros::delay(500);
    openclaw();
    pros::delay(500);
    //chassis.moveToPoint(-48,-14,270,{.forwards = false});
    left_mg.move_velocity(-50);
    right_mg.move_velocity(-50);
    pros::delay(1000);
    left_mg.move_velocity(0);
    right_mg.move_velocity(0);

    
    // openclaw();

    // pros::delay(2000);
    // chassis.moveToPoint(-48,-5,1000,{.forwards=false});

    // the end

}

void autonleftneat(int left) {
    chassis.setPose(-60,0,270);

    //firstheight(); // 😋😋COMMENT THIS OUT IF YOU GET IT WORKING
    rel_liftup(); // 😋😋UNCOMMENT THIS IF YOU GET IT WORKING

    chassis.moveToPoint(-58,0,270,{.forwards=false});
    pros::delay(500);
    spintesty();

    chassis.moveToPoint(-49,0,2000,{.forwards=false});
    chassis.turnToHeading(270 - left*90,1200,{.maxSpeed=30});
    //firstheight();
    pros::delay(1500);
    // I CHANGED THINGS STARTING HERE. WENT FROM -24 TO -18 (leeway for aligner carry)
    chassis.moveToPoint(-49,-18,3000,{.maxSpeed = 30});
    // tries to go a bit more far than it needs for aligner. then sets to where it is acutally at (ngl I think this is a bit different but a few inches won't matter)
    pros::delay(2000);
    chassis.setPose(-49,-16,270 - left*90);

    firstscoreheight(); // 😋😋COMMENT OUT IF YOU GET RELATIVES WORKING 
    // rel_liftdown(); // 😋😋UNCOMMENT THIS IF YOU GET RELATIVES WORKING

    openclaw();
    pros::delay(500);

    chassis.moveToPoint(-49,-12,3000,{.forwards=false}); // this is backing off, if code up to this point works you can use it

}

// if left = 1, normal, else, left = -1
void autonleftneatskills(int left){  
    chassis.setPose(-60,0,270);

    //firstheight(); // 😋😋COMMENT THIS OUT IF YOU GET IT WORKING
    rel_liftup(); // 😋😋UNCOMMENT THIS IF YOU GET IT WORKING

    chassis.moveToPoint(-58,0,270,{.forwards=false});
    pros::delay(500);
    spintesty();

    chassis.moveToPoint(-49,0,2000,{.forwards=false});
    chassis.turnToHeading(270 - left*90,1200,{.maxSpeed=30});
    //firstheight();
    pros::delay(1500);
    // I CHANGED THINGS STARTING HERE. WENT FROM -24 TO -18 (leeway for aligner carry)
    chassis.moveToPoint(-49,-18,3000,{.maxSpeed = 30});
    // tries to go a bit more far than it needs for aligner. then sets to where it is acutally at (ngl I think this is a bit different but a few inches won't matter)
    pros::delay(2000);
    chassis.setPose(-49,-16,270 - left*90);

    firstscoreheight(); // 😋😋COMMENT OUT IF YOU GET RELATIVES WORKING 
    // rel_liftdown(); // 😋😋UNCOMMENT THIS IF YOU GET RELATIVES WORKING

    openclaw();
    pros::delay(500);

    chassis.moveToPoint(-49,-12,3000,{.forwards=false}); // this is backing off, if code up to this point works you can use it

    // parking
    chassis.moveToPoint(-49,0,3000,{.forwards=false});

    chassis.turnToHeading(90,1200);

    chassis.moveToPoint(-12,0,3000);

    // the end

}

void autonrightneat(int left){  
    //doesn't work???
    chassis.setPose(-60,0,270);

    //firstheight(); // 😋😋COMMENT THIS OUT IF YOU GET IT WORKING
    rel_liftup(); // 😋😋UNCOMMENT THIS IF YOU GET IT WORKING

    chassis.moveToPoint(-58,0,270,{.forwards=false});
    pros::delay(500);
    spintesty();

    chassis.moveToPoint(-47,0,2000,{.forwards=false});
    chassis.turnToHeading(0,1200,{.maxSpeed=30});
    //firstheight();
    pros::delay(1500);
    // I CHANGED THINGS STARTING HERE. WENT FROM -24 TO -18 (leeway for aligner carry)
    chassis.moveToPoint(-47,35,3000,{.maxSpeed = 50});
    // tries to go a bit more far than it needs for aligner. then sets to where it is acutally at (ngl I think this is a bit different but a few inches won't matter)
    chassis.setPose(-47,16,0); //REMOVE THIS???
    pros::delay(2000);

    firstscoreheight(); // 😋😋COMMENT OUT IF YOU GET RELATIVES WORKING 
    // rel_liftdown(); // 😋😋UNCOMMENT THIS IF YOU GET RELATIVES WORKING

    openclaw();
    pros::delay(500);

    chassis.moveToPoint(-47,12,3000,{.forwards=false}); // this is backing off, if code up to this point works you can use it


    // the end

}

void toggleauto() {
    chassis.setPose(-60,0,270);
    //toggles.move(127);
    //pros::delay(500);
    //toggles.move(0);
    firstheight();
    chassis.moveToPoint(-58,0,270,{.forwards=false});
    pros::delay(500);
    spintesty();
    chassis.moveToPoint(-55,0,2000,{.forwards=false});
}

void testscorestuff(){
    firstheight();
    chassis.setPose(0,0,0);
    chassis.moveToPoint(0,10,1500);
    pros::delay(1500);
    firstscoreheight();
    pros::delay(100); 
    openclaw();
    
}

void PIDtuna(){
    // set position to x:0, y:0, heading:0
    chassis.setPose(0, 0, 0);
    // turn to face heading 90 with a very long timeout
    chassis.turnToHeading(90, 4000);
    // chassis.moveToPoint(0, 24, 4000);
}


#pragma region real

bool sensortesty = true;
int lastopen;

void opcontrol() { 

    while (true) {
        // wonky drive
        printf("\nleft lift%d", lefttliftmotor.get_position());
        printf(" right lift%d",rightliftmotor.get_position());
        // printf("confidence%d ", clawsensor.get_confidence());
        // printf("size%d ", clawsensor.get_object_size());
        printf("toggles%d", toggles.get_position_all());
        // printf("lIFT Position: %lf\n",rightliftmotor.get_position());
        // printf("lIFT angle: %lf\n",spinny.get_angle());

        // closes claw: variable millis
        // dirve out, if drove out, then automatically raises the lift

        int dir = master.get_analog(ANALOG_LEFT_Y) + master.get_analog(ANALOG_RIGHT_Y);
        int turn = master.get_analog(ANALOG_LEFT_X);
        
        right_mg.move(dir - turn);
        left_mg.move(dir + turn);

        //claw
        if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)){
            openclaw();
            lastopen = pros::millis();
        }
        else if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B)){
            closeclaw();
        }

        //toggles
        if (master.get_digital(pros::E_CONTROLLER_DIGITAL_X)){
            toggles.move(127);
        }
        else{
            toggles.move(0);
        }

        //lift
        if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R1)){
            rightliftmotor.move(127);
            lefttliftmotor.move(127);
        }
        else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2)){
            rightliftmotor.move(-30);
            lefttliftmotor.move(-30); //was 67
        }
        else{
            rightliftmotor.move_velocity(0);
            lefttliftmotor.move_velocity(0);
        }

        //auton
        if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_LEFT)){
            liftrel_attempt(900,1000);
            // FIRST VARIABLE IS THE TICKS TO SPIN, SECOND IS THE PROS DELAY.
            // IF YOU CHANGE ONE YOU WILL HAVE TO CHANGE THE OTHER
            // YOU NEED PROS DELAY!!
            // but not too much or it will be too slow
        }
        if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_RIGHT)){
            //autonleftneatskills(1); //was -1
            //autonleftneat(-1);
            //autonrightneat(1); //actualy right side??
            PIDtuna();
            //autonrightneat(-1);
            //toggleauto();
        }

        //distance sensor on claw claw sensor - endisable
        if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_UP)){
            sensortesty = !sensortesty;
        }

        //if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN)){
        //    autonskillsreal();
        //}
        //wow it closes on its own lol
        if(sensortesty){
            if(clawsensor.get() < 41 && pros::millis() - lastopen >= 3000) closeclaw();
            // else openclaw();
        }
        
        pros::delay(20);
    }
}

void autonomous() {
    // RMEMEER TO FIX THIS!!
    //autonleft(1);
    //autonright(1); used to be auton neat?
    //autonrightneat(1);
    autonleftneat(1);
    //toggleauto();
    //autonrightneat(1);
}

#pragma endregion real