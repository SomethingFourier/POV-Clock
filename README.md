# POV-Clock
Persistence-of-Vision LED Clock

This is an LED clock that makes use of persistence-of-vision to display time and temperature. The time can be set using the rotary encoder and 2 buttons (there are 3, but one was not used in the current iteration).

-------

This project was made in collaboration with 2 others: Joshua Sevick and Kolby Kriegelstein.

I was responsible for the PCB design, Real-time Clock (RTC), and implementing the rotary encoder's drivers in the RTC. All group members made their own drivers for the UART, ADC (for temperature), and the bar of 16 LEDs.


The design is based on the NXP MKL16Z MCU and was programmed in C++.

-------

## How to Use:
Time is set to zero by default. To set the time, press the edit button and use the rotary encoder to set hour and minute to desired number (switch between hour and minute mode using the hr/min button. If you experience difficulty seeing the time you are setting the clock to, connect a serial cable to the UART pins, and using an application such as PuTTY with a baud of 9600, you can see the time getting updated as you rotate the encoder. If using a terminal, connect the +5V pin. If using a PC, ***do not*** connect the +5V pin.

To see the time, flick your eyes across the LEDs. Moving one's head does not achieve the desired effect well. 

-------

## Current Issues
1. Floating button (fixed):
> The button to toggle edit mode (to set time) was not pulled up. After some investigation, I realized the problem was that I failed to properly setup the pull-up resistor on that GPIO pin. The clock is now usable.
2. Adding LED brightness control
> The goal is to make the third, currently unused, button toggle between the rotary encoder editing time and editing LED brightness. This could, however, be achieved simply by making the min/hour toggle button simply toggle between min/hr/LED brightness. There could be another, better purpose of the third button, but I haven't come up with one yet. Maybe just resetting the clock? Maybe to push everything forward or backward for daylight savings time?
3. Making an enclosure
> I plan on making an enclosure for this very soon. Should be simple. Just a box with buttons on it to actuate the PCB buttons.
