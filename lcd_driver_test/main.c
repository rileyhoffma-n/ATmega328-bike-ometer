/*
 * lcd_driver_test.c
 *
 * Created: 6/9/2026 12:43:10 PM
 * Author : shelj
 */ 

#include <avr/io.h>
#define  F_CPU 1000000UL
#include <util/delay.h>
#include "odometer_FSM.h"
#include "timer1.h"
#include "timer0.h"
#include "EEPROM328.h"
#include <stdio.h>	//for sprintf()

void recoverEEPROM(){	//updates the persistent variables with the stored values
	wheelCircumference = readEEPROM_32(CIRCUMFERENCE_EEPROM);
	hundredthsTraveledLifetime = readEEPROM_32(HUNDREDTHS_EEPROM);
	minutesLifetime = readEEPROM_8(MINUTES_EEPROM);
	hoursLifetime = readEEPROM_8(HOURS_EEPROM);
	daysLifetime = readEEPROM_32(DAYS_EEPROM);
}

void storeEEPROM(){		//stores the values of the persistent variables into EEPROM
	updateEEPROM_32(CIRCUMFERENCE_EEPROM, wheelCircumference);
	updateEEPROM_32(HUNDREDTHS_EEPROM, hundredthsTraveledLifetime);
	updateEEPROM_8(MINUTES_EEPROM, minutesLifetime);
	updateEEPROM_8(HOURS_EEPROM, hoursLifetime);
	updateEEPROM_32(DAYS_EEPROM, daysLifetime);
}


int main(void)
{
	LCD_POWER_ON();	//give power to te LCD TESTTESTTESTTESTTESTTESTTESTTESTTESTTESTTESTTEST
	uint8_t saddr = 0x27;
	I2C_init();	//initialize the twi module
	LCD_init(saddr, LCD_backpack_2004, LCD_displayon_hidecursor, LCD_left2right_noshift);	//initialize LCD screen
	init_tcnt1();	//initialize the wheel speed timer
	init_tcnt0();	//initialize heartbeat timer
	buttons_init();	//initialize the buttons
	
	//Read variables from EEPROM
	recoverEEPROM();
	
	tempCircumference = wheelCircumference;	//make them the same on startup, AFTER YOU READ EEPROM STORED VALUE INTO wheelCircumference
	sei();
	
	calculateFactorsForDistance();	//initialize odometer for new wheel size
	
	rawSpeed = 0;
	
	present_state = RIDE;	//have the FSM start in the RIDE state by default
	sprintf(line1Buff, "    CURRENT RIDE    ");
	sprintf(line2Buff, "                    ");
	sprintf(line3Buff, "           MI/H     ");
	sprintf(line4Buff, "             MI     ");
	
	LCD_update_image(saddr);
	
	//flags for main loop
	//COMBINE THEM INTO ONE VARIABLE WITH MACROS ONCE YOU KNOW IT WORKS
	updatePageFlag = 0x00; //part of the FSM
	uint8_t updateRIDEFlag = 0x00;
	uint8_t updateLIFETIMEFlag = 0x00;

	while(1){
		
		if(oneSecondFlag){	//if one second has elapsed, update the time
			increase_ride_time();
			oneSecondFlag = 0x00;	//clear the one second flag
			decrementSleepCountdown();
		}
		
		if(pressedFlag){	//if a button has been pressed
				
			fsm(present_state, getInput());	//Run the FSM
			//by calling get_input(), you are evaluatin the buttons and clearin te button pressed flag
			//the fsm function will set the  update page flag if a transition occurred
			
			resetSleepCountdown();	//the system is being used, so wait longer to sleep	
		}
		
		if(wheelRevCompleted){
			addDistance();	//see if the distance has changed if a new wheel revolution occurred
			resetSleepCountdown();	//the system is being used, so wait longer to sleep
		}
		
		if(hundredMillisecondFlag){	//if 100ms have elapsed, time to refresh the LCD values
			hundredMillisecondFlag = 0x00;	//clear the flag
			
			if(wheelRevCompleted){	//if a wheel revolution has been completed in the last 100ms
				
				calculateRawSpeed();	//then calculate the raw speed
				//this also clears the revolution flag
			}
			else{	//if no revolution has been completed, apply decay if necessary
				decay_raw_speed();	//evaluates current pulse width and decays speed
				interpret_rawSpeed();
			}
			
			if(present_state == RIDE){
				//update the distance/speed display variables
				interpret_rawSpeed();
				interpret_distance(hundredthsTraveled);
				
				sprintf(rideBuff, "%02u:%02u:%02u%02u.%02u%04lu.%02u", hoursRide, minutesRide, secondsRide, wholeSpeed, fracSpeed, wholeDistance, fracDistance);
				//update the speed, time and distance buffer
				//then do the update ride function which only updates these values, not the other words on the screen
				updateRIDEFlag = 0xFF;
			}
			else if(present_state == LIFETIME){
				interpret_distance(hundredthsTraveledLifetime);
				sprintf(lifetimeBuff, "%05lu:%02u:%02u%05lu.%02u", daysLifetime, hoursLifetime, minutesLifetime, wholeDistance, fracDistance);
				
				//update the time buffer
				updateLIFETIMEFlag = 0xFF;
			}
		}
		
		if(updatePageFlag){	//if the page has been changed by the FSM, update i
			LCD_update_image(saddr);
			
			//update page
			updatePageFlag = 0x00;	//clear flag
		}
		if(updateRIDEFlag){	//only true if on the RIDE page AND a new rev occurred, if so , update the ride values like speed, time etc
			updateRideLCD(saddr);	//only updates the values on the screen, not the words which are constant
			
			//update RIDE
			updateRIDEFlag = 0x00;	//clear flag
		}
		if(updateLIFETIMEFlag){	//only true if on the LIFETIME page
			//TEMPORARY FOR TESTING
			updateLifetimeLCD(saddr);
			
			//update LIFETIME
			updateLIFETIMEFlag = 0x00;	//clear flag
		}
			
		
		
// 		if(pressedFlag){	//if a button has been pressed 
// 			
// 			buttons_eval();	//evaluate the buttons
// 			
// 			if(buttonState & 0x02){	//if button 1 was pressed
// 				button1presses++;
// 				sprintf(line1Buff, "Button 1: %d", button1presses);	//update LCD
// 			}
// 			if(buttonState & 0x04){	//if button 2 was pressed
// 				button2presses++;
// 				sprintf(line2Buff, "Button 2: %d", button2presses);	//update LCD
// 			}
// 			if(buttonState & 0x08){	//if button 3 was pressed
// 				button3presses++;
// 				sprintf(line3Buff, "Button 3: %d", button3presses);	//update LCD
// 			}
// 		
// 			LCD_update_image(saddr);	//update the LCD afterwards
// 		}
		
/* TEST FOR COUNTING SECONDS */		
// 		if(oneSecondFlag){	//if one second has elapsed
// 			SECONDSTEST++;	//increment seconds
// 			oneSecondFlag = 0x00;	//clear the flag
// 			sprintf(line2Buff, "Seconds: %d", SECONDSTEST);	//update LCD line
// 			LCD_update_image(saddr);	//update the LCD to show the new time
// 			
// 		}
		
		
/* TEST FOR UPDATING SPEED CONTINUOUSLY*/
// 		if(wheelRevCompleted){	//check if a new "revolution" has been completed
// 			rawSpeed = calculateRawSpeed();	//then calculate the raw speed
// 			
// 			wholeMPH = rawSpeed / 100;
// 			fracMPH = (rawSpeed % 100);
// 			
// 			sprintf(speedBuff, "%d.%02d", wholeMPH, fracMPH);
// 			updateSpeedLCD(saddr);
// 			
// 			}
	
	}
}

