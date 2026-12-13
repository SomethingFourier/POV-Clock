#ifndef DPOV_H
#define DPOV_H
#include <stdint.h>



class dPOV {
	public:
		dPOV();
	
	//Public API
		void Init();
		void SetDisplayTemp(int temperature);
		void SetDisplayTime(int time);
		void Display();

	
	private:
		enum {
       numFontIndexTableEntries = 16,
       numFontTableEntries = 1485,
     };
		static const int16_t fontIndexPov[numFontIndexTableEntries];
		dPOV(const dPOV&);
		void operator=(const dPOV&);
		int displayBuffer[200];
		static const uint16_t font[numFontTableEntries];
		int bookmark = 0;
		int displayCounter = 0;
};
extern dPOV g_dPOV;
#endif  // DPOV_H