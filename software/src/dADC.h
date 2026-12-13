#ifndef dADC_H
#define dADC_H
#include <stdint.h>



class dADC {
	public:
		dADC();
	
	//Public API
		void Init();
		int GetTemperature();
		void InterruptADC();
	
	private:
		enum {
       numThermistorTableEntries = 120,
       adcChannelThermistor = 12,
       adcChannelLight = 13,
     };
		int result;
		int highTemp;
		int lowTemp;
		static const uint16_t thermistorValues[numThermistorTableEntries];
		dADC(const dADC&);
		void operator=(const dADC&);
		
		
		
};
extern dADC g_dADC;
#endif  // dADC_H