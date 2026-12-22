/*
 * Project:     P.E.T Mini - GPIO Testbench
 * File:        gpio_tester.ino
 * Created On:  12.04.2026
 * Last Update: 12.04.2026
 * Author:      Arihua
 * 
 * Description: Real-time digital input diagnostic tool for the Seeed Studio 
 *              XIAO MG24 Sense. Monitors pins D0–D10 and prints state changes 
 *              to the Serial Monitor.
 * 
 * Output Legend:
 *   D[i]: 0  -> Connected to GND (Active / Pulled Low)
 *   D[i]: 1  -> Disconnected / Floating (Pulled High via internal pull-up)
 * 
 * WARNING: XIAO MG24 GPIOs operate at 3.3V logic ONLY. Applying 5V will 
 *          permanently damage the microcontroller!
 */

const int Pins[] = {D0,D1,D2,D3,
                    D4,D5,D6,D7,
                     D8,D9,D10
                    };

// Number of entries in Pins.
const int numPins = sizeof(Pins)/sizeof(Pins[0]); 

//Text Buffer 
char message[32]; 

// Previous readings; initialized to HIGH in setup() for INPUT_PULLUP.
bool preState[numPins];

void setup() {
  // put your setup code here, to run once:

  Serial.begin(115200);

  //Caputres a milisecond to use for later 
  unsigned long timeout_start = millis();

// Wait until Serial is ready or five seconds have elapsed.
  while((!Serial) && (millis() - timeout_start < 5000)){}
  
  //GND Config! For 3.3V Config use Pulldown!
  for(int i=0; i < numPins; i++ ){
    pinMode(Pins[i], INPUT_PULLUP);

    preState[i] = 1;
  } 
  Serial.println("=========XIAO's GPIO Tester is Ready to Run==========");

}

void loop() {
  // put your main code here, to run repeatedly:
  for(int i=0; i < numPins; i++){
    bool state = digitalRead(Pins[i]);

    if(state != preState[i]){
    // Format text within the buffer size and add a null terminator.
      snprintf(message, sizeof(message), "D%d: %d", i, state);
      Serial.println(message);
    }  

    preState[i] = state;
  }
}

