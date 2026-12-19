Program for "converting" an expression pedal to MIDI, written for Adafruit ItsyBitsy ATmega32U4 (5V). The connected computer recognizes the Arduino as a MIDI device and can use it in DAWs etc. The expression pedal I am using is a "Lead Foot LFX-1", which at the time of writing can be bought for 22.7 EUR at Thomann.

**How it works:**  
The Arduino applies 5V over the pedal (which itself is just a potentiometer), from which the "resulting" voltage is read by one of the Arduinos analog pins (A0). The Arduino then converts this signal to a value between 0-127, which then is sent as a MIDI message to the connected computer.

The program has support for displaying the MIDI values on a display, specifically the "SSD1306" by Soldered Electronics. Enable this feature by un-commenting "#define OLED". To make the display responsive, increase the I2C clock values from 100,000 to e.g. 400,000 in the OLED_Display class constructor in OLED-Display-SOLDERED.h (the file is in their Arduino library).
