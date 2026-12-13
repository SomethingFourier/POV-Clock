#ifndef dROT_H
#define dROT_H
#include <stdint.h>
class dROT {
public:


  dROT();
    
  // Public API

  void Init();
  void Turn();
	int Get(); // grabs value on encoder
	void Zero(); // zeros out value on rotary encoder


private:
	int lastState;
	int currentState;
	volatile int increment;
  const static int inputMask = 0x30;
};

// The dROT driver instance is defined in main.cpp.
//
extern dROT g_dROT;

#endif  // dROT_H