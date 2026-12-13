
#include <MKL16Z4.h>
#include <stdint.h>
#include "dLED.h"
#include "dUART.h"
#include "dADC.h"
#include "dPOV.h"
#include "dRTC.h"
#include "dROT.h"
 
dUART g_dUART;
dLED g_dLED;
dADC g_dADC;
dPOV g_dPOV;
dRTC g_dRTC;
dROT g_dROT;
	
int main () {
	g_dUART.Init();
	g_dLED.Init();
	g_dADC.Init();
	g_dROT.Init();
	g_dRTC.Init();
	g_dPOV.Init();
	g_dPOV.SetDisplayTime(g_dRTC.GetTime());
	
	g_dLED.LEDBrightness(25);

	
	while(1) {

		// Final Main
		
		if (g_dRTC.edit) {
			g_dRTC.EditTime();
		}
		//end final main
	}
}