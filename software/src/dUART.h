#ifndef dUART_H
#define dUART_H
#include <stdint.h>



class dUART {
	public:
		dUART();
	
	//Public API
		void Init();
		void Transmit();
		void Receive();
		bool Send(char *buffer, unsigned length);
	
	private:
		char transmitBuffer[100]; // Buffer array for transmit
		int transmitBufferCount;
		char receiveBuffer[100]; // Buffer array for receive
		int receiveBufferCount = 0;
		bool busy;
		dUART(const dUART&);
		void operator=(const dUART&);
		
};
extern dUART g_dUART;
#endif  // dUART_H