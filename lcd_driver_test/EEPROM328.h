/*
 * EEPROM328.h
 *
 * Created: 9/10/2026 3:03:11 PM
 *  Author: shelj
 */ 


#ifndef EEPROM328_H_
#define EEPROM328_H_

#include <avr/io.h>

/*THE EEPROM HAS AT LEAST 100,000 WRITE/ERASE CYCLES*/
//be sure to keep track of the addresses

/**** GLOBALS ****/


/**** MACROS ****/
//PLACE THE ADDRESSES OF VARIABLES HERE SO THAT YOU DON'T MIX THEM UP
#define CIRCUMFERENCE_EEPROM 0	//uint32 so 0-3
#define HUNDREDTHS_EEPROM 4		//uint32 so 4-7
#define MINUTES_EEPROM 8		//uint8 so 8
#define HOURS_EEPROM 9			//uint8 so 9
#define DAYS_EEPROM	10			//uint32 so 10-13

/**** CALLABLE FUNCTIONS ****/
void updateEEPROM_8(uint16_t address, uint8_t data);	//places uint8_t data into address of EEPROM if it is different than what's already there
void updateEEPROM_16(uint16_t address, uint16_t data);	//places low byte of uint16_t data into address, and high byte into address + 1
void updateEEPROM_32(uint16_t address, uint32_t data);	//places the low byte at address, the 2nd lsb at address + 1, etc
uint8_t readEEPROM_8(uint16_t address);	//returns the byte stored at address in EEPROM
uint16_t readEEPROM_16(uint16_t address);	//reads two consecutive bytes from EEPROM starting at address
uint32_t readEEPROM_32(uint16_t address);	//reads four consecutive bytes from EEPROM starting at address

/**** INTERNAL FUNCTIONS ****/
void writeEEPROM(uint16_t address, uint8_t data);	//writes data into address of EEPROM regardless of what is there

#endif /* EEPROM328_H_ */