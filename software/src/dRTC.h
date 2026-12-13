#ifndef dRTC_H
#define dRTC_H

#include <stdint.h>

class dRTC {
public:
	
	dRTC();

	// Public API
	void Init();
	void EditTime();
	int GetTime(); // gets time variable
	int GetRTC(); // gets seconds timer from RTC
	void EditToggle(); // toggles edit mode on/off
	void TimeTypeToggle(); // toggles timeTypeEdit
	void ToggleBrightnessEdit();
	volatile int time; // 4 digit number which holds clockface time
	volatile bool edit; // edit mode on/off  (true:false -> on:off)

private:
	volatile bool timeTypeEdit; // change hours or minutes (true:false -> hour:minute)
	volatile bool brightnessEdit;
	uint8_t userHour; // time variables for edit mode
	uint8_t userMinute; // time variables for edit mode
  dRTC(const dRTC&);
  void operator=(const dRTC&);
};

extern dRTC g_dRTC;

#endif  // dRTC_H