#include "MIDIUSB.h"

// #define DEBUG
// #define OLED

#ifdef OLED
  #include "OLED-Display-SOLDERED.h"
#endif

// ---|CONSTANTS|---
// analog constants
static uint8_t analog_pin {A0};
static const int analog_max_val {930};
static const uint8_t analog_min_val {0};
static const float min_analog_avg_diff {3.0f};
// midi constants
static const uint8_t midi_max_val {127};
static const uint8_t midi_min_val {0};
static const uint8_t midi_channel {0};
static const uint8_t midi_control_nr {0};
#ifdef OLED
  // display constants
  static unsigned long display_time {1500}; // in milliseconds
  static uint8_t text_size {7};
#endif
// -----------------

#ifdef OLED
  static OLED_Display display;
  static unsigned long time_at_display {0}; // in milliseconds
#endif

void setup() {
  #ifdef DEBUG
    // Set up printing ability
    Serial.begin(115200);
    while (!Serial); // wait until initialized
  #endif

  #ifdef OLED
    // Initialize display
    if (!display.begin()) {
      #ifdef DEBUG
        Serial.println("Failed to initialize display");
      #endif
    }
    // Remove splash screen
    display.clearDisplay();
    display.display();

    // Setup for drawing text
    display.setTextSize(text_size);
    display.setTextColor(SSD1306_WHITE);
  #endif
}

void loop() {
  // Read analog pin
  int analog_val {analogRead(analog_pin)};
  
  static int prev_analog_val_1 {analog_val};
      // static int prev_analog_val_2 {analog_val};
      // static int prev_analog_val_3 {analog_val};
  
  // float analog_avg {0.25f * (analog_val + prev_analog_val_1 + prev_analog_val_2 + prev_analog_val_3)};
  float analog_avg {0.5f * (analog_val + prev_analog_val_1)};
  static float prev_analog_avg {-100.0f}; // initialize with impossible value

  #ifdef DEBUG
    Serial.println(analog_avg);
  #endif

  if (fabsf(analog_avg - prev_analog_avg) > min_analog_avg_diff) { // to prevent "noise updates"
    // Convert to midi data range (0-127)
    uint8_t midi_val {midi_max_val * (analog_avg / analog_max_val)}; // calculate midi value
    midi_val = constrain(midi_val, midi_min_val, midi_max_val); // constrain it
    static uint8_t prev_midi_val {255}; // store previous midi value (initialized with impossible value so midi message is sent at first loop iteration)

    if (midi_val != prev_midi_val) {
      send_midi(midi_val);
      prev_midi_val = midi_val;
      // (slow loop if not reading the messages.
      //  to read, do "aseqdump -p 24:0" (or whatever port listed from "aseqdump -l") )
      
      #ifdef OLED
        display_nr(midi_val);
      #endif
    }
    
    prev_analog_avg = analog_avg;
  }
  #ifdef OLED
    else if (millis() - time_at_display > display_time) { // turn off display if value not changed for a while
      display.clearDisplay();
      display.display();
    }
  #endif

      // prev_analog_val_3 = prev_analog_val_2;
      // prev_analog_val_2 = prev_analog_val_1;
  prev_analog_val_1 = analog_val;
}

static void send_midi(const uint8_t _midi_val) {
  // 0x0B = event type for "control change" (see MIDIUSB_write.ino)
  // see section 4 https://www.usb.org/sites/default/files/midi10.pdf
  // (cB Bn pp vv   -   c = cable nr, n = midi channel, pp = control number, vv = value)
  midiEventPacket_t midi_event {0x0B, 0xB0 | midi_channel, midi_control_nr, _midi_val};
  MidiUSB.sendMIDI(midi_event);
  MidiUSB.flush();
}

#ifdef OLED
  static void display_nr(const uint8_t _nr) {
    display.clearDisplay();
    display.setCursor(0, 0);
    char str[4] {}; // 3 numbers + null character
    const char* message {itoa((int)_nr, str, 10)}; // int to ascii
    display.print(message);
    display.display();
    time_at_display = millis();
  }
#endif

// change name of device in /home/(username)/.arduino15/packages/adafruit/hardware/avr/1.4.15/boards.txt