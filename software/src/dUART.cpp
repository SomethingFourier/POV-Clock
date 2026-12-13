
#include "dUART.h"
#include <MKL16Z4.h>
#include <stdint.h>

dUART::dUART() {
}

void dUART::Init() {
	// Initialization of the dUART driver set up of corret registiors 
 // not return values
	SIM->SCGC5 |= SIM_SCGC5_PORTA_MASK;// turning on the clock of PortA and Uart0 so they cna be used
	SIM->SCGC4 |= SIM_SCGC4_UART0_MASK;
	
	SIM->SOPT2 &= ~SIM_SOPT2_PLLFLLSEL_MASK; // Clock set up so that you get a Clock of 46MHz
	SIM->SOPT2 |= (SIM->SOPT2 &~SIM_SOPT2_UART0SRC_MASK) |SIM_SOPT2_UART0SRC(1);
	
	UART0->BDH |= 0x1; // Set the Baud Rate of 9600 
	UART0->BDL |= 0x11;
	
	UART0->C4  |= 0xF; // Seting Over Sampling Rate which is use to set Baud Rate  as Br = Bc/((OSR+1)*BRm)
	UART0->C2  |=  (UART_C2_RIE_MASK | UART_C2_RE_MASK | UART_C2_TE_MASK); // Enalbes the RX and TX and the RX intrreput
	
	PORTA->PCR[1] = (PORTA->PCR[1] &~PORT_PCR_MUX_MASK) | PORT_PCR_MUX(2); // Seting the PortA for Rx and Tx
	PORTA->PCR[2] = (PORTA->PCR[2] &~PORT_PCR_MUX_MASK) | PORT_PCR_MUX(2);
	NVIC_EnableIRQ(UART0_IRQn); // Enables the NVIC Intrrupt the Uart0
	
}//void dUART::Init()

void dUART::Transmit() {
	// Transmite handler for UART to send a char over serial Port
// no return values 
	  //GPIOE->PTOR |= 0x400000; //  Debug LED
	
	if (transmitBufferCount > 0) { // check to see if we are at the end of the message being transmited
		UART0->D = transmitBuffer[transmitBufferCount]; // Send the message in the TX buffer to the Uart0 D for Transmit
		transmitBuffer[transmitBufferCount] = 0; // set the current value to 0
		transmitBufferCount --; // go to the reduce the current coutn
	}
	else {
		UART0->D = transmitBuffer[transmitBufferCount]; // Send the last char of the message
		transmitBuffer[transmitBufferCount] = 0; // set that value to 0
		UART0->C2 &= ~UART_C2_TIE_MASK; // Set inturrpet flag to 0
	}

}//void dUART::Transmit()

void dUART::Receive() {
	// RX handler for Uart to recive message to send
// no return values
	if (receiveBufferCount <= 100) { // check to see if count is under the char limit
		uint8_t income = UART0->D; // Temp value to use in handler
		if ( income == 0x0d) { // check for end charater for windows enter of 13
			receiveBuffer[receiveBufferCount] = income; // copys the income char into the reciver bugg into the count of Rx
			receiveBufferCount += 1; // incrementesse the book mark
			for(int i = 0; i < receiveBufferCount; i ++) { // for loop to enter the next char in message
				if ((receiveBuffer[i] > 96) && (receiveBuffer[i] < 123)) { // if char is a English alphebet
					receiveBuffer[i] = receiveBuffer[i]-32;// Convertin to lower case to unper case
				}
			}
			Send(receiveBuffer,receiveBufferCount); // Send message 
			receiveBufferCount = 0;// rset buff count for next message
		}
		else {
			receiveBuffer[receiveBufferCount] = income;  // Enter the end chater
			receiveBufferCount += 1; // add to count
		}
	}
}

bool dUART::Send(char *buf, unsigned len) {
	//Fuction to send the message and message lenght and tigger Transmit interurrpt
// Returns a bool if message was reveiced or not
	//All this function does is put our message in the buffer and return true
	if ((len <= 100)| (busy == false) ) { // Check to see if busy or if the lenght to big
		transmitBufferCount = len;// set the buff len to of the message
		for(unsigned i=0; i <len; i++) { // for loop to put message in the the transmite 
			transmitBuffer[i] = buf[len-i-1];
		}
		busy = true;// setting busy flag
		
		UART0->C2 |= UART_C2_TIE_MASK;// Set up the Transmit inturrput
		busy = false;// busy flag about
		return true; // message was able to Transmit
	}
	else {
		return false; // mesage could not be transmitted
	}
	
}//bool dUART::Send(char *buf, unsigned len)