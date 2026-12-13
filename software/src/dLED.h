#ifndef dLED_H
#define dLED_H
#include <stdint.h>



class dLED {
public:
	dLED();
	//Public API
	void Init();
	void BlinkingLED();
	void BlinkingLEDv3();
	void UpdateLED(uint16_t pattern);
	void LEDBrightness(int input);
  int GetBrightness();
 
 private:
	uint8_t currentBrightness = 0;
	uint16_t num = 0x8000; // uint_16 value for the 16 LEds
	int cMask = 0xFC00; // Mask for C port
  dLED(const dLED&);
  void operator=(const dLED&);
};

extern dLED g_dLED;

#endif  // dLED_H