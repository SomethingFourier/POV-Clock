#include <MKL16Z4.h>
#include "dROT.h"
#include <stdint.h>

dROT::dROT() { // constructor
	increment = 0;
}

void dROT::Init() {
	SIM->SCGC5 = (SIM->SCGC5 &~SIM_SCGC5_PORTA_MASK)| 1 << SIM_SCGC5_PORTA_SHIFT; // This turns on clock for port A
	
	PORTA->PCR[4] = (PORTA->PCR[4] &~ PORT_PCR_MUX_MASK) | PORT_PCR_MUX(1); // enables pin 4 of port A to be PT
	PORTA->PCR[4] = (PORTA->PCR[4] &~ PORT_PCR_IRQC_MASK) | PORT_PCR_IRQC(0b1011); // enables interupt request on either a rising or falling edge of pin 4
	
	PORTA->PCR[5] = (PORTA->PCR[5] &~ PORT_PCR_MUX_MASK) | PORT_PCR_MUX(1); // enables pin 5 of port A to be PT
	PORTA->PCR[5] = (PORTA->PCR[5] &~ PORT_PCR_IRQC_MASK) | PORT_PCR_IRQC(0b1011); // enables interupt request on either a rising or falling edge of pin 5
	
	NVIC_EnableIRQ(PORTA_IRQn); // enables processing of interrupts generated from port A
	
	lastState = ((PTA->PDIR & inputMask) >> 4);
}

void dROT::Turn() {
	//currentState = ((PTA->PDIR & inputMask) >> 4);
	currentState = ((PTA->PDIR >> 4) & 1) | (((PTA->PDIR >> 5) & 1) << 1);
	
	if((currentState == 00) & (lastState == 01)) {
		if (increment == 59)
			increment = 59;
		else
			increment++;
	}
	else if((currentState == 00) & (lastState == 10)) {
		if (increment == 0)
			increment = 0;
		else
			increment--;
	}
	else if((currentState == 10) & (lastState == 00)) {
		if (increment == 59)
			increment = 59;
		else
			increment++;
	}
	else if((currentState == 10) & (lastState == 11)) {
		if (increment == 0)
			increment = 0;
		else
			increment--;
	}
	else if((currentState == 11) & (lastState == 10)) {
		if (increment == 59)
			increment = 59;
		else
			increment++;
	}
	else if((currentState == 11) & (lastState == 01)) {
		if (increment == 0)
			increment = 0;
		else
			increment--;
	}
	else if((currentState == 01) & (lastState == 11)) {
		if (increment == 59)
			increment = 59;
		else
			increment++;
	}
	else if((currentState == 01) & (lastState == 00)) {
		if (increment == 0)
			increment = 0;
		else
			increment--;
	}
	lastState = currentState;
}	

void dROT::Zero() {
	increment = 0;
}

int dROT::Get() {
	return increment;
}