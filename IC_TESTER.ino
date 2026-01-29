#define SPI_DEFAULT_FREQ 24000000
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <Fonts/FreeSerif12pt7b.h>

#define TFT_CS    28
#define TFT_DC    30
#define TFT_RST   26

#define RED_LED    22
#define GREEN_LED  23
#define BUZZER     2

// Buttons
#define BTN_UP     4
#define BTN_DOWN   5
#define BTN_SELECT 6
#define BTN_START  7

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

// Colors
uint16_t orange = tft.color565(255, 108, 12);

// Menu items
const char* menuItems[] = {
  "LED Test",
  "IC Test",
  "Transistor Test",
  "INFO"
};

// IC list
const char* icList[] = {
  "7400 Quad NAND", "7402 Quad NOR", "7404 Hex NOT", "7408 Quad AND", "7432 Quad OR", "7486 Quad XOR", "7474 Dual Flip-Flop", 
  "7475 Latch", "74138 3->8 Decoder", "74139 Dual 2->4 Decoder", "74141 BCD->Decimal", "74157 Multiplexer", "74158 Multiplexer", "74160 Counter",
  "4001 Quad NOR", "4011 Quad NAND", "4013 D Flip-Flop", "4017 Johnson Counter", "4020 Counter", "4050 Buffer", "4066 Quad Analog Switch", "4070 XOR", "4071 OR", "4081 AND",
  "CD4051 8->1 Mux", "CD4052 4->1 Mux", "CD4053 2->1 Mux", 
  "74HC595 SIPO Register", "74HC165 PISO Register", "74HC164 Shift Register"
};

// Pins for testing (ZIF socket)
int pins[16] = {34,38,36,40,42,44,46,48,49,47,45,43,41,39,37,35};

int totalItems = sizeof(menuItems) / sizeof(menuItems[0]);
int totalICs = sizeof(icList) / sizeof(icList[0]);

int currentIndex = 0;
int previousIndex = 0;
int menuIndex = 0;
int icIndex = 0;

int menuStartY = 55;
int lineHeight = 15;

// ------------------- SETUP -------------------
void setup() {
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_SELECT, INPUT_PULLUP);
  pinMode(BTN_START, INPUT_PULLUP);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  showMenu();
  Serial.begin(9600);
  startup();
}

// ------------------- LOOP -------------------
void loop() {
  if(menuIndex == 0) handleMainMenu();
  else if(menuIndex == 1) handleLEDTest();
  else if(menuIndex == 2) handleICMenu();
  else if(menuIndex == 3) handleTransistorTest();
  else if(menuIndex == 4) handleInfo();
}

// ------------------- BUTTON & BUZZER -------------------
bool buttonPressed(int pin) {
  if(digitalRead(pin)==LOW) { 
    delay(20); 
    if(digitalRead(pin)==LOW) {
      while(digitalRead(pin)==LOW);
      delay(20); 
      return true;
    }
  }
  return false;
}
void beep(int freq, int duration){ tone(BUZZER,freq); delay(duration); noTone(BUZZER); }

void result(bool pass) {
  if(pass) {
    digitalWrite(GREEN_LED, HIGH);
    beep(1700, 100);
  } else {
    digitalWrite(RED_LED, HIGH);
    beep(500, 500);
  }
  delay(1000);
  beep(1000, 50);
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
}

// ------------------- MENU -------------------
void showMenu() {
  tft.fillScreen(ST77XX_BLACK);
  tft.setCursor(15,15);
  tft.setTextSize(1);
  tft.setFont(&FreeSerif12pt7b);
  tft.setTextColor(orange);
  tft.print("Start Testing !");
  tft.drawLine(10,30,150,30,ST77XX_WHITE);
  tft.setFont();
  for(int i=0;i<totalItems;i++) drawMenuLine(i,i==currentIndex);
}

void drawMenuLine(int index,bool selected){
  int y = menuStartY + index * lineHeight;
  tft.setCursor(15,y);
  if(selected){ 
    tft.setTextColor(ST77XX_GREEN,ST77XX_BLACK);
    tft.print("> ");
  } else { 
    tft.setTextColor(ST77XX_WHITE,ST77XX_BLACK); 
    tft.print("  ");
  }
  tft.println(menuItems[index]);
}

void updateMenuSmooth(){ drawMenuLine(previousIndex,false); drawMenuLine(currentIndex,true); }

void handleMainMenu(){
  if(buttonPressed(BTN_UP)) { 
    beep(2000,20); 
    previousIndex = currentIndex; 
    currentIndex--; 
    if(currentIndex<0) currentIndex=totalItems-1; 
    updateMenuSmooth();
  }
  if(buttonPressed(BTN_DOWN)) { 
    beep(2000,20); 
    previousIndex = currentIndex; 
    currentIndex++; 
    if(currentIndex >= totalItems) currentIndex=0; 
    updateMenuSmooth();
  }
  if(buttonPressed(BTN_SELECT)) { 
    beep(1000,50); 
    menuIndex=currentIndex + 1; 
    tft.fillScreen(ST77XX_BLACK);
    if(menuIndex==1) showLEDInstructions();
    if(menuIndex==2) showICMenu();
    if(menuIndex==3) showTransistorInstructions();
    if(menuIndex==4) showInfo();
  }
}

//INFO
void showInfo() {
  char* dev[4] = {"SWARAJ", "DEEPAK", "RAHUL", "AKSHRIK"};
  int listStart = 60;

  tft.setCursor(24,15);
  tft.setTextSize(1);
  tft.setFont(&FreeSerif12pt7b);
  tft.setTextColor(ST77XX_MAGENTA);
  tft.print("MADE BY");
  tft.drawLine(10,30,150,30,ST77XX_WHITE);
  //back
  tft.setCursor(15,45);
  tft.setTextSize(1);
  tft.setFont();
  tft.setTextColor(ST77XX_BLUE);
  tft.print("< Back");

  for(int i=0; i<4; i++) {
    tft.setCursor(20,listStart+(14 * i));
    tft.setTextSize(1);
    tft.setFont();
    tft.setTextColor(ST77XX_CYAN);
    tft.print(String(i + 1) + ". " + dev[i]);
  }
}

void handleInfo() {
  if(buttonPressed(BTN_SELECT)) {
    beep(1000,50); 
    menuIndex=0; 
    showMenu();
  }
}

// ------------------- LED TEST -------------------
void showLEDInstructions() {
  tft.setCursor(25,15);
  tft.setTextSize(1);
  tft.setFont(&FreeSerif12pt7b);
  tft.setTextColor(ST77XX_YELLOW);
  tft.print("LED TEST");
  tft.drawLine(10,30,150,30,ST77XX_WHITE);
  //back
  tft.setCursor(15,45);
  tft.setTextSize(1);
  tft.setFont();
  tft.setTextColor(ST77XX_BLUE);
  tft.print("< Back");
  //start
  tft.setCursor(20,67);
  tft.setTextSize(1);
  tft.setFont();
  tft.setTextColor(ST77XX_RED);
  tft.print("Press Start Button!");
}

void handleLEDTest() {
  if(buttonPressed(BTN_SELECT)) {
    beep(1000,50); 
    menuIndex=0; 
    showMenu();
  } 
  if(buttonPressed(BTN_START)) {
    beep(500,100);
    testLED();
  }
}

void testLED() {
  for (int a = 0; a < 16; a++) {
    for (int c = 0; c < 16; c++) {

      if (a == c) continue;

      int an = pins[a];
      int ca = pins[c];

      // ----- Test direction 1 -----
      pinMode(an, OUTPUT);
      pinMode(ca, INPUT_PULLUP);   // <<< stabilizes the input
      digitalWrite(an, LOW);       // LED forward bias -> should pull ca LOW

      delay(2);
      int r1 = digitalRead(ca);

      pinMode(an, INPUT);
      pinMode(ca, INPUT);

      // ----- Test direction 2 -----
      pinMode(ca, OUTPUT);
      pinMode(an, INPUT_PULLUP);
      digitalWrite(ca, LOW);       // LED forward bias other direction

      delay(2);
      int r2 = digitalRead(an);

      pinMode(an, INPUT);
      pinMode(ca, INPUT);

      // ----- Decision -----
      if (r2 == LOW && r1 == HIGH) {
        showResults(a+1, c+1, true);
        return true;
      }
      if (r1 == LOW && r2 == HIGH) {
        showResults(c+1, a+1, true);
        return true;
      }

    }
  }

  // Serial.println("No LED found");
  showResults(0, 0, false);
  return false;
}

void showResults(int a, int c, bool pass) {
  tft.fillRect(0, 50, 160, 80, ST77XX_BLACK);
  if(pass) {
    tft.setCursor(40,60);
    tft.setTextColor(ST77XX_GREEN);
    tft.println("TEST PASSED !");

    tft.setCursor(20,75);
    tft.println("Anode (+) -> " + String(a));
    tft.setCursor(20,90);
    tft.println("Cathode (-) -> " + String(c));
  } else {
    tft.setCursor(40,60);
    tft.setTextColor(ST77XX_RED);
    tft.println("TEST FAILED !");
  }
  result(pass);
}

// ------------------- TRANSISTOR TEST -------------------
void showTransistorInstructions() {
  tft.setCursor(8,15);
  tft.setTextSize(1);
  tft.setFont(&FreeSerif12pt7b);
  tft.setTextColor(ST77XX_YELLOW);
  tft.print("TRANSISTOR");
  tft.drawLine(10,30,150,30,ST77XX_WHITE);
  //back
  tft.setCursor(15,45);
  tft.setTextSize(1);
  tft.setFont();
  tft.setTextColor(ST77XX_BLUE);
  tft.print("< Back");
  //start
  tft.setCursor(20,67);
  tft.setTextSize(1);
  tft.setFont();
  tft.setTextColor(ST77XX_RED);
  tft.print("Press Start Button!");
}
void handleTransistorTest() { 
  if(buttonPressed(BTN_SELECT)) { 
    beep(1000,50); 
    menuIndex=0; 
    showMenu(); 
  } 
  if(buttonPressed(BTN_START)) { 
    beep(500,100); 
    testTransistor(); 
  }
}
struct TransistorInfo {
  int B;
  int C;
  int E;
  String type; // "NPN" or "PNP"
  bool pass;
};

// Test a 16-pin ZIF for transistors without external resistors
TransistorInfo testTransistor16(int pins[16], int delayTime = 20) {
  TransistorInfo result = {-1, -1, -1, "None", false};

  // Set all pins as INPUT initially
  for (int i = 0; i < 16; i++) pinMode(pins[i], INPUT);

  for (int b = 0; b < 16; b++) {
    pinMode(pins[b], OUTPUT); // Base pin
    digitalWrite(pins[b], LOW); // Initialize low

    for (int c = 0; c < 16; c++) {
      if (c == b) continue;

      for (int e = 0; e < 16; e++) {
        if (e == b || e == c) continue;

        // Set collector and emitter as INPUT_PULLUP
        pinMode(pins[c], INPUT_PULLUP);
        pinMode(pins[e], INPUT_PULLUP);

        // --- Test as NPN ---
        digitalWrite(pins[b], HIGH); // drive base HIGH
        delay(delayTime);

        int ceConduction = !digitalRead(pins[c]); // LOW = current flows
        int eState       = !digitalRead(pins[e]);

        digitalWrite(pins[b], LOW); // reset base
        delay(1);

        if (ceConduction && eState) {
          result = {b+1, c+1, e+1, "NPN", true};
          return result;
        }

        // --- Test as PNP ---
        digitalWrite(pins[b], LOW); // drive base LOW
        delay(delayTime);

        ceConduction = !digitalRead(pins[c]);
        eState       = !digitalRead(pins[e]);

        digitalWrite(pins[b], HIGH); // reset base
        delay(1);

        if (ceConduction && eState) {
          result = {b+1, c+1, e+1, "PNP", true};
          return result;
        }
      }
    }

    pinMode(pins[b], INPUT); // reset base
  }

  return result; // No transistor found
}

void testTransistor() { 
  tft.fillRect(0, 50, 160, 80, ST77XX_BLACK);

  tft.setCursor(50,75);
  tft.setTextColor(ST77XX_YELLOW);
  tft.setFont();
  tft.println("TESTING...");

  TransistorInfo t = testTransistor16(pins, 5);

  tft.fillRect(0, 50, 160, 80, ST77XX_BLACK);

  if(t.pass) {
    tft.setCursor(40,60);
    tft.setTextColor(ST77XX_GREEN);
    tft.println("TEST PASSED !");
    tft.setCursor(20,75);
    tft.println("Base -> " + String(t.B));
    tft.setCursor(20,87);
    tft.println("Collector -> " + String(t.C));
    tft.setCursor(20,99);
    tft.println("Emitter -> " + String(t.E));
    tft.setCursor(20,111);
    tft.println("Type -> " + String(t.type));
  } else {
    tft.setCursor(40,60);
    tft.setTextColor(ST77XX_RED);
    tft.println("TEST FAILED !");
  }

  result(t.pass);
}

// ------------------- IC TEST -------------------
void showICMenu() { 
  tft.setCursor(20,15);
  tft.setTextSize(1);
  tft.setFont(&FreeSerif12pt7b);
  tft.setTextColor(ST77XX_YELLOW);
  tft.print("SELECT IC");
  tft.drawLine(10,30,150,30,ST77XX_WHITE);
  //start
  tft.setCursor(15,75);
  tft.fillRect(0, 40, 160, 80, ST77XX_BLACK);
  tft.setFont();
  tft.setTextColor(ST77XX_WHITE);
  tft.print(icList[icIndex]);

  tft.setCursor(40,100);
  tft.setTextColor(ST77XX_RED);
  tft.print("Start Testing!");
  //back
  tft.setCursor(15,45);
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_BLUE);
  tft.print("< Back");
}

bool icInstructor = true;

void handleICMenu(){
  if(buttonPressed(BTN_UP) && icInstructor) { 
    icIndex--; 
    if(icIndex<0) icIndex=totalICs-1; 
    showICMenu(); 
    beep(1500,30);
  }
  if(buttonPressed(BTN_DOWN) && icInstructor) {
    icIndex++; 
    if(icIndex>=totalICs) icIndex=0; 
    showICMenu(); 
    beep(1500,30);
  }
  if(buttonPressed(BTN_START)) { 
    beep(500,100); 
    runICTest(icIndex);
  }
  if(buttonPressed(BTN_SELECT)) {
    beep(1000,50); 
    menuIndex = 0;
    icInstructor = true;
    showMenu(); 
  }
}

void showIcResult(bool pass) {
  tft.setCursor(15,67);
  tft.fillRect(0, 40, 160, 80, ST77XX_BLACK);
  tft.setFont();
  tft.setTextColor(ST77XX_WHITE);
  tft.print(icList[icIndex]);
  //back
  tft.setCursor(15,45);
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_BLUE);
  tft.print("< Back");
  tft.setCursor(40,85);

  if(pass) {
    tft.setTextColor(ST77XX_GREEN);
    tft.print("TEST PASSED !");
  }  else {
    tft.setTextColor(ST77XX_RED);
    tft.print("TEST FAILED !");
  }
  result(pass);
}

void runICTest(int idx) {
  switch (idx) {
    case 0:
      if(icInstructor) {
        showInstructions(16,7);
      } else {
        bool t = test7400();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 1:
      if(icInstructor) {
        showInstructions(16,7);
      } else {
        bool t = test7402();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 2:
      if(icInstructor) {
        showInstructions(16,7);
      } else {
        bool t = test7404();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 3:
      if(icInstructor) {
        showInstructions(16,7);
      } else {
        bool t = test7408();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 4:
      if(icInstructor) {
        showInstructions(16,7);
      } else {
        bool t = test7432();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 5:
      if(icInstructor) {
        showInstructions(16,7);
      } else {
        bool t = test7486();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 6:
      if(icInstructor) {
        showInstructions(16,7);
      } else {
        bool t = test7474();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 7:
      if(icInstructor) {
        showInstructions(5,12);
      } else {
        bool t = test7475();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 8:
      if(icInstructor) {
        showInstructions(16,8);
      } else {
        bool t = test74138();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 9:
      if(icInstructor) {
        showInstructions(16,8);
      } else {
        bool t = test74139();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 10:
      if(icInstructor) {
        showInstructions(5,12);
      } else {
        bool t = test74141();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 11:
      if(icInstructor) {
        showInstructions(16,8);
      } else {
        bool t = test74157();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 12:
      if(icInstructor) {
        showInstructions(16,8);
      } else {
        bool t = test74158();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 13:
      if(icInstructor) {
        showInstructions(16,8);
      } else {
        bool t = test74160();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 14:
      if(icInstructor) {
        showInstructions(16,7);
      } else {
        bool t = test4001();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 15:
      if(icInstructor) {
        showInstructions(16,7);
      } else {
        bool t = test4011();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 16:
      if(icInstructor) {
        showInstructions(16,7);
      } else {
        bool t = test4013();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 17:
      if(icInstructor) {
        showInstructions(16,8);
      } else {
        bool t = test4017();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 18:
      if(icInstructor) {
        showInstructions(16,8);
      } else {
        bool t = test4020();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 19:
      if(icInstructor) {
        showInstructions(16,8);
      } else {
        bool t = test4050();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 20:
      if(icInstructor) {
        showInstructions(16,7);
      } else {
        bool t = test4066();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 21:
      if(icInstructor) {
        showInstructions(16,7);
      } else {
        bool t = test4070();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 22:
      if(icInstructor) {
        showInstructions(16,7);
      } else {
        bool t = test4071();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 23:
      if(icInstructor) {
        showInstructions(16,7);
      } else {
        bool t = test4081();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 24:
      if(icInstructor) {
        showInstructions(16,8);
      } else {
        bool t = test4051();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 25:
      if(icInstructor) {
        showInstructions(16,8);
      } else {
        bool t = test4052();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 26:
      if(icInstructor) {
        showInstructions(16,8);
      } else {
        bool t = test4053();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 27:
      if(icInstructor) {
        showInstructions(16,8);
      } else {
        bool t = test74HC595();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 28:
      if(icInstructor) {
        showInstructions(16,8);
      } else {
        bool t = test74HC165();
        showIcResult(t);
        icInstructor = true;
      }
      break;
    case 29:
      if(icInstructor) {
        showInstructions(16,8);
      } else {
        bool t = test74HC164();
        showIcResult(t);
        icInstructor = true;
      }
      break;
  }
}

void showInstructions(int vcc, int gnd) {
  tft.fillScreen(ST77XX_BLACK);
  tft.setCursor(16,15);
  tft.setTextSize(1);
  tft.setFont(&FreeSerif12pt7b);
  tft.setTextColor(ST77XX_YELLOW);
  tft.print("IC TESTING");
  tft.drawLine(10,30,150,30,ST77XX_WHITE);
  //start
  tft.setCursor(15,67);
  tft.fillRect(0, 40, 160, 80, ST77XX_BLACK);
  tft.setFont();
  tft.setTextColor(ST77XX_WHITE);
  tft.println("Connect these Pins :-");
  tft.setCursor(25,77);
  tft.setTextColor(ST77XX_YELLOW);
  tft.println("VCC (+5v) -> " + String(vcc));
  tft.setCursor(25,89);
  tft.setTextColor(ST77XX_YELLOW);
  tft.println("GND (0v) -> " + String(gnd));

  tft.setCursor(40,105);
  tft.setTextColor(ST77XX_RED);
  tft.print("Start Testing!");
  //back
  tft.setCursor(15,45);
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_BLUE);
  tft.print("< Back");
  
  icInstructor = false;
}

bool test7400() {
  // 7400 NAND gates (4 gates)
  // Using your ZIF pin mapping:
  // pins[0] = ZIF 1, pins[1] = ZIF 2, ... pins[15] = ZIF 16
  int A[4] = {0, 3, 11, 14};  // ZIF pins for A inputs
  int B[4] = {1, 4, 10, 13};  // ZIF pins for B inputs
  int Y[4] = {2, 5, 9, 12};   // ZIF pins for Y outputs

  // NAND truth table: A, B -> Y
  int T[4][3] = {
    {0,0,1},
    {0,1,1},
    {1,0,1},
    {1,1,0}
  };

  for (int g = 0; g < 4; g++) {
    pinMode(pins[A[g]], OUTPUT);
    pinMode(pins[B[g]], OUTPUT);
    pinMode(pins[Y[g]], INPUT);

    for (int t = 0; t < 4; t++) {
      digitalWrite(pins[A[g]], T[t][0]);
      digitalWrite(pins[B[g]], T[t][1]);
      delay(3);
      if (digitalRead(pins[Y[g]]) != T[t][2]) return false;
    }
  }

  return true;
}

bool test7402() {
  int A[4] = {2,5,10,13};
  int B[4] = {3,6,11,14};
  int Y[4] = {1,4,12,15};

  // NOR truth table: A, B, Y
  int T[4][3] = {
    {0,0,1},
    {0,1,0},
    {1,0,0},
    {1,1,0}
  };

  for (int g = 0; g < 4; g++) {
    pinMode(pins[A[g]-1], OUTPUT);
    pinMode(pins[B[g]-1], OUTPUT);
    pinMode(pins[Y[g]-1], INPUT);

    for (int t = 0; t < 4; t++) {
      digitalWrite(pins[A[g]-1], T[t][0]);
      digitalWrite(pins[B[g]-1], T[t][1]);
      delay(3);
      if (digitalRead(pins[Y[g]-1]) != T[t][2]) return false;
    }
  }
  return true;
}

bool test7404() {
  int A[6] = {1,3,5,11,13,15};   // inputs
  int Y[6] = {2,4,6,10,12,14};   // outputs

  for (int g = 0; g < 6; g++) {
    pinMode(pins[A[g]-1], OUTPUT);
    pinMode(pins[Y[g]-1], INPUT);

    digitalWrite(pins[A[g]-1], LOW);
    delay(2);
    if (digitalRead(pins[Y[g]-1]) != HIGH) return false;

    digitalWrite(pins[A[g]-1], HIGH);
    delay(2);
    if (digitalRead(pins[Y[g]-1]) != LOW) return false;
  }
  return true;
}

bool test7408() {
  int A[4] = {1,4,11,14};
  int B[4] = {2,5,12,15};
  int Y[4] = {3,6,10,13};

  // AND truth table: A, B, Y
  int T[4][3] = {
    {0,0,0},
    {0,1,0},
    {1,0,0},
    {1,1,1}
  };

  for (int g = 0; g < 4; g++) {
    pinMode(pins[A[g]-1], OUTPUT);
    pinMode(pins[B[g]-1], OUTPUT);
    pinMode(pins[Y[g]-1], INPUT);

    for (int t = 0; t < 4; t++) {
      digitalWrite(pins[A[g]-1], T[t][0]);
      digitalWrite(pins[B[g]-1], T[t][1]);
      delay(3);
      if (digitalRead(pins[Y[g]-1]) != T[t][2]) return false;
    }
  }
  return true;
}

bool test7432() {
  int A[4] = {1,4,11,14};
  int B[4] = {2,5,12,15};
  int Y[4] = {3,6,10,13};

  // OR truth table: A, B, Y
  int T[4][3] = {
    {0,0,0},
    {0,1,1},
    {1,0,1},
    {1,1,1}
  };

  for (int g = 0; g < 4; g++) {
    pinMode(pins[A[g]-1], OUTPUT);
    pinMode(pins[B[g]-1], OUTPUT);
    pinMode(pins[Y[g]-1], INPUT);

    for (int t = 0; t < 4; t++) {
      digitalWrite(pins[A[g]-1], T[t][0]);
      digitalWrite(pins[B[g]-1], T[t][1]);
      delay(3);
      if (digitalRead(pins[Y[g]-1]) != T[t][2]) return false;
    }
  }
  return true;
}

bool test7486() {
  int A[4] = {1,4,11,14};
  int B[4] = {2,5,12,15};
  int Y[4] = {3,6,10,13};

  // XOR truth table: A, B, Y
  int T[4][3] = {
    {0,0,0},
    {0,1,1},
    {1,0,1},
    {1,1,0}
  };

  for (int g = 0; g < 4; g++) {
    pinMode(pins[A[g]-1], OUTPUT);
    pinMode(pins[B[g]-1], OUTPUT);
    pinMode(pins[Y[g]-1], INPUT);

    for (int t = 0; t < 4; t++) {
      digitalWrite(pins[A[g]-1], T[t][0]);
      digitalWrite(pins[B[g]-1], T[t][1]);
      delay(3);
      if (digitalRead(pins[Y[g]-1]) != T[t][2]) return false;
    }
  }
  return true;
}

bool test7474() {
  // FF1
  int CLR1 = 1, D1 = 2, CLK1 = 3, PRE1 = 4, Q1 = 5, nQ1 = 6;
  // FF2
  int CLR2 = 15, D2 = 14, CLK2 = 13, PRE2 = 12, Q2 = 11, nQ2 = 10;

  int CLR[2] = {CLR1, CLR2};
  int D[2]   = {D1,   D2};
  int CLK[2] = {CLK1, CLK2};
  int PRE[2] = {PRE1, PRE2};
  int Q[2]   = {Q1,   Q2};
  int nQ[2]  = {nQ1,  nQ2};

  for (int f = 0; f < 2; f++) {
    pinMode(pins[CLR[f]-1], OUTPUT);
    pinMode(pins[D[f]-1],   OUTPUT);
    pinMode(pins[CLK[f]-1], OUTPUT);
    pinMode(pins[PRE[f]-1], OUTPUT);
    pinMode(pins[Q[f]-1],   INPUT);
    pinMode(pins[nQ[f]-1],  INPUT);

    // --- Test CLEAR (active LOW)
    digitalWrite(pins[PRE[f]-1], HIGH);
    digitalWrite(pins[CLR[f]-1], LOW);
    delay(3);
    if (digitalRead(pins[Q[f]-1]) != LOW) return false;
    digitalWrite(pins[CLR[f]-1], HIGH);

    // --- Test PRESET (active LOW)
    digitalWrite(pins[PRE[f]-1], LOW);
    delay(3);
    if (digitalRead(pins[Q[f]-1]) != HIGH) return false;
    digitalWrite(pins[PRE[f]-1], HIGH);

    // --- Test D latch on rising clock
    // write 0
    digitalWrite(pins[D[f]-1], LOW);
    digitalWrite(pins[CLK[f]-1], LOW);
    delay(2);
    digitalWrite(pins[CLK[f]-1], HIGH); // rising edge
    delay(2);
    if (digitalRead(pins[Q[f]-1]) != LOW) return false;

    // write 1
    digitalWrite(pins[D[f]-1], HIGH);
    digitalWrite(pins[CLK[f]-1], LOW);
    delay(2);
    digitalWrite(pins[CLK[f]-1], HIGH);
    delay(2);
    if (digitalRead(pins[Q[f]-1]) != HIGH) return false;
  }

  return true;
}

bool test7475() {
  //vcc -> 5
  //gnd -> 12
  const int D[2]     = {2, 3};
  const int Genable  = 4;
  const int Q[2]     = {16, 15};
  const int nQ[2]    = {1, 14};

  // Set pin modes
  pinMode(pins[Genable - 1], OUTPUT);
  for (int i = 0; i < 2; i++) {
    pinMode(pins[D[i] - 1], OUTPUT);
    pinMode(pins[Q[i] - 1], INPUT);
    pinMode(pins[nQ[i] - 1], INPUT);
  }

  // Test transparent mode: G = HIGH → Q follows D
  digitalWrite(pins[Genable - 1], HIGH);

  // Test for both latches
  for (int i = 0; i < 2; i++) {
    // D = 0
    digitalWrite(pins[D[i] - 1], LOW);
    delay(3);
    if (digitalRead(pins[Q[i] - 1]) != LOW) return false;
    if (digitalRead(pins[nQ[i] - 1]) != HIGH) return false;

    // D = 1
    digitalWrite(pins[D[i] - 1], HIGH);
    delay(3);
    if (digitalRead(pins[Q[i] - 1]) != HIGH) return false;
    if (digitalRead(pins[nQ[i] - 1]) != LOW) return false;
  }

  // Test latch mode: G = LOW → latch the last D value
  digitalWrite(pins[Genable - 1], LOW);
  delay(5);
  // For our test, we left D = HIGH, so latch output should be HIGH /Q LOW
  for (int i = 0; i < 2; i++) {
    if (digitalRead(pins[Q[i] - 1]) != HIGH) return false;
    if (digitalRead(pins[nQ[i] - 1]) != LOW) return false;
  }

  return true;
}

bool test74138() {
  //vcc -> 16
  //gnd -> 8
  int A0 = 1, A1 = 2, A2 = 3;
  int G1 = 6, G2A = 4, G2B = 5;   // G2A/G2B are active LOW

  int Y[8] = {7, 9, 10, 15, 14, 13, 12, 11};

  pinMode(pins[A0-1], OUTPUT);
  pinMode(pins[A1-1], OUTPUT);
  pinMode(pins[A2-1], OUTPUT);
  pinMode(pins[G1-1], OUTPUT);
  pinMode(pins[G2A-1], OUTPUT);
  pinMode(pins[G2B-1], OUTPUT);

  for (int i = 0; i < 8; i++) pinMode(pins[Y[i]-1], INPUT);

  // Enable the device
  digitalWrite(pins[G1-1], HIGH);
  digitalWrite(pins[G2A-1], LOW);
  digitalWrite(pins[G2B-1], LOW);

  // Test all 8 combinations
  for (int v = 0; v < 8; v++) {
    digitalWrite(pins[A0-1], (v & 1) ? HIGH : LOW);
    digitalWrite(pins[A1-1], (v & 2) ? HIGH : LOW);
    digitalWrite(pins[A2-1], (v & 4) ? HIGH : LOW);
    delay(3);

    for (int y = 0; y < 8; y++) {
      int out = digitalRead(pins[Y[y]-1]);
      if (y == v) {
        if (out != LOW) return false;   // active output must be LOW
      } else {
        if (out != HIGH) return false;  // inactive outputs must be HIGH
      }
    }
  }

  return true;
}

bool test74139() {
  //vcc -> 16
  //gnd -> 8

  // Inputs for both decoders
  int A0[2] = {2, 14};
  int A1[2] = {3, 13};
  int G[2]  = {1, 15};

  // Outputs for both decoders
  int Y[2][4] = {
    {4, 5, 6, 7},      // decoder 1
    {12, 11, 10, 9}   // decoder 2
  };

  // Configure pins
  for (int d = 0; d < 2; d++) {
    pinMode(pins[A0[d] - 1], OUTPUT);
    pinMode(pins[A1[d] - 1], OUTPUT);
    pinMode(pins[G[d] - 1], OUTPUT);

    for (int i = 0; i < 4; i++)
      pinMode(pins[Y[d][i] - 1], INPUT);
  }

  // Test both decoders independently
  for (int d = 0; d < 2; d++) {
    // Enable (active LOW)
    digitalWrite(pins[G[d] - 1], LOW);

    // Test all 4 input combinations
    for (int v = 0; v < 4; v++) {
      digitalWrite(pins[A0[d] - 1], (v & 1) ? HIGH : LOW);
      digitalWrite(pins[A1[d] - 1], (v & 2) ? HIGH : LOW);
      delay(3);

      for (int y = 0; y < 4; y++) {
        int out = digitalRead(pins[Y[d][y] - 1]);
        if (y == v) {
          if (out != LOW) return false;   // selected output must be LOW
        } else {
          if (out != HIGH) return false;  // others must be HIGH
        }
      }
    }

    // Disable test: G = HIGH → all outputs HIGH
    digitalWrite(pins[G[d] - 1], HIGH);
    delay(2);
    for (int y = 0; y < 4; y++)
      if (digitalRead(pins[Y[d][y] - 1]) != HIGH) return false;
  }

  return true;
}

bool test74141() {
  //vcc -> 5
  //gnd -> 12
  // Inputs (BCD)
  int A = 3;   // LSB
  int B = 6;
  int C = 7;
  int D = 4;   // MSB

  // Outputs Y0–Y9 (active LOW)
  int Y[10] = {16,15,8,9,13,14,11,10,11,2};

  // Configure inputs
  pinMode(pins[A-1], OUTPUT);
  pinMode(pins[B-1], OUTPUT);
  pinMode(pins[C-1], OUTPUT);
  pinMode(pins[D-1], OUTPUT);

  // Configure outputs
  for (int i = 0; i < 10; i++)
    pinMode(pins[Y[i]-1], INPUT);

  // Test valid BCD 0–9
  for (int v = 0; v < 10; v++) {
    digitalWrite(pins[A-1], (v & 1) ? HIGH : LOW);
    digitalWrite(pins[B-1], (v & 2) ? HIGH : LOW);
    digitalWrite(pins[C-1], (v & 4) ? HIGH : LOW);
    digitalWrite(pins[D-1], (v & 8) ? HIGH : LOW);

    delay(3);

    for (int y = 0; y < 10; y++) {
      int out = digitalRead(pins[Y[y]-1]);
      if (y == v) {
        if (out != LOW) return false;   // selected line must be LOW
      } else {
        if (out != HIGH) return false;  // others must remain HIGH
      }
    }
  }

  // Illegal BCD 10–15 → all outputs HIGH
  for (int v = 10; v < 16; v++) {
    digitalWrite(pins[A-1], (v & 1));
    digitalWrite(pins[B-1], (v & 2));
    digitalWrite(pins[C-1], (v & 4));
    digitalWrite(pins[D-1], (v & 8));

    delay(3);

    for (int y = 0; y < 10; y++)
      if (digitalRead(pins[Y[y]-1]) != HIGH) return false;
  }

  return true;
}

bool test74157() {
  //vcc -> 16
  //gnd -> 8
  // Select and Enable
  int S = 1;
  int G = 15;  // active LOW

  // Inputs (I0 and I1 for each channel)
  int I0[4] = {2, 5, 11, 14};
  int I1[4] = {3, 6, 10, 13};

  // Outputs
  int Y[4]  = {4, 7, 9, 12};

  // Configure pins
  pinMode(pins[S-1], OUTPUT);
  pinMode(pins[G-1], OUTPUT);

  for (int i = 0; i < 4; i++) {
    pinMode(pins[I0[i]-1], OUTPUT);
    pinMode(pins[I1[i]-1], OUTPUT);
    pinMode(pins[Y[i]-1],  INPUT);
  }

  // Enable chip
  digitalWrite(pins[G-1], LOW);

  // Test both select modes S = 0 → I0, S = 1 → I1
  for (int s = 0; s < 2; s++) {
    digitalWrite(pins[S-1], s ? HIGH : LOW);

    for (int i = 0; i < 4; i++) {
      // Set I0 and I1 = opposite values for clean check
      digitalWrite(pins[I0[i]-1], LOW);
      digitalWrite(pins[I1[i]-1], HIGH);
      delay(2);

      int out = digitalRead(pins[Y[i]-1]);

      if (s == 0) {
        // should output I0 = LOW
        if (out != LOW) return false;
      } else {
        // should output I1 = HIGH
        if (out != HIGH) return false;
      }
    }
  }

  // Disable test: G = HIGH → outputs HIGH (forced)
  digitalWrite(pins[G-1], HIGH);
  delay(2);
  for (int i = 0; i < 4; i++)
    if (digitalRead(pins[Y[i]-1]) != HIGH) return false;

  return true;
}

bool test74158() {
  //vcc -> 16
  //gnd -> 8
  // Select and Enable
  int S = 1;
  int G = 15;  // active LOW

  // Inputs (I0 and I1 for each channel)
  int I0[4] = {2, 5, 11, 14};
  int I1[4] = {3, 6, 10, 13};

  // Outputs (inverted!)
  int Y[4]  = {4, 7, 9, 12};

  // Configure pins
  pinMode(pins[S-1], OUTPUT);
  pinMode(pins[G-1], OUTPUT);

  for (int i = 0; i < 4; i++) {
    pinMode(pins[I0[i]-1], OUTPUT);
    pinMode(pins[I1[i]-1], OUTPUT);
    pinMode(pins[Y[i]-1],  INPUT);
  }

  // Enable chip
  digitalWrite(pins[G-1], LOW);

  // Test both select states: S = 0 → I0, S = 1 → I1
  for (int s = 0; s < 2; s++) {
    digitalWrite(pins[S-1], s ? HIGH : LOW);

    for (int i = 0; i < 4; i++) {
      // Assign opposite values so reading is unambiguous
      digitalWrite(pins[I0[i]-1], LOW);
      digitalWrite(pins[I1[i]-1], HIGH);
      delay(2);

      int out = digitalRead(pins[Y[i]-1]);

      if (s == 0) {
        // Selected input = I0 = LOW, but output is inverted → HIGH
        if (out != HIGH) return false;
      } else {
        // Selected input = I1 = HIGH, inverted → LOW
        if (out != LOW) return false;
      }
    }
  }

  // Disable test: G = HIGH → all outputs HIGH (inverted disabled state)
  digitalWrite(pins[G-1], HIGH);
  delay(2);
  for (int i = 0; i < 4; i++)
    if (digitalRead(pins[Y[i]-1]) != HIGH) return false;

  return true;
}

bool test74160() {
  //vcc -> 16
  //gnd -> 8
  // Inputs
  int CLR  = 1;   // active LOW
  int CLK  = 2;
  int D0   = 3;
  int D1   = 4;
  int D2   = 5;
  int D3   = 6;
  int ENP  = 7;
  int ENT  = 10;
  int LOAD = 9;   // active LOW

  // Outputs
  int Q[4] = {14, 13, 12, 11};

  // Configure pins
  pinMode(pins[CLR-1],  OUTPUT);
  pinMode(pins[CLK-1],  OUTPUT);
  pinMode(pins[ENP-1],  OUTPUT);
  pinMode(pins[ENT-1],  OUTPUT);
  pinMode(pins[LOAD-1], OUTPUT);
  pinMode(pins[D0-1],   OUTPUT);
  pinMode(pins[D1-1],   OUTPUT);
  pinMode(pins[D2-1],   OUTPUT);
  pinMode(pins[D3-1],   OUTPUT);

  for (int i = 0; i < 4; i++)
    pinMode(pins[Q[i]-1], INPUT);

  // ---------- TEST 1: ASYNC CLEAR ----------
  digitalWrite(pins[CLR-1], LOW);
  delay(2);
  digitalWrite(pins[CLR-1], HIGH);

  for (int i = 0; i < 4; i++)
    if (digitalRead(pins[Q[i]-1]) != LOW)
      return false;   // should be 0000

  // Enable counter
  digitalWrite(pins[ENP-1], HIGH);
  digitalWrite(pins[ENT-1], HIGH);

  // ---------- TEST 2: COUNT FROM 0 TO 9 ----------
  for (int count = 0; count < 10; count++) {
    // Rising clock edge
    digitalWrite(pins[CLK-1], LOW);
    digitalWrite(pins[CLK-1], HIGH);
    delay(3);

    for (int b = 0; b < 4; b++) {
      int expected = (count >> b) & 1;
      if (digitalRead(pins[Q[b]-1]) != expected)
        return false;
    }
  }

  // After 9 → next count must go to 0
  digitalWrite(pins[CLK-1], LOW);
  digitalWrite(pins[CLK-1], HIGH);
  delay(3);

  for (int i = 0; i < 4; i++)
    if (digitalRead(pins[Q[i]-1]) != LOW)
      return false;

  // ---------- TEST 3: LOAD ----------
  // Set load inputs to 1010 (10)
  digitalWrite(pins[D0-1], LOW);
  digitalWrite(pins[D1-1], HIGH);
  digitalWrite(pins[D2-1], LOW);
  digitalWrite(pins[D3-1], HIGH);

  digitalWrite(pins[LOAD-1], LOW);   // activate load
  digitalWrite(pins[CLK-1], LOW);
  digitalWrite(pins[CLK-1], HIGH);   // load occurs on rising edge
  digitalWrite(pins[LOAD-1], HIGH);
  delay(3);

  int expect[4] = {0,1,0,1}; // 1010
  for (int i = 0; i < 4; i++)
    if (digitalRead(pins[Q[i]-1]) != expect[i])
      return false;

  return true;
}

bool test4001() {
  //vcc -> 16
  //gnd -> 7
  int A[4] = {1, 5, 10, 14};
  int B[4] = {2, 6, 11, 15}; 
  int Y[4] = {3, 4, 12, 13}; 

  // NOR truth table: A, B, Y
  int T[4][3] = {
    {0, 0, 1},
    {0, 1, 0},
    {1, 0, 0},
    {1, 1, 0}
  };

  for (int g = 0; g < 4; g++) {
    pinMode(pins[A[g]-1], OUTPUT);
    pinMode(pins[B[g]-1], OUTPUT);
    pinMode(pins[Y[g]-1], INPUT);

    for (int t = 0; t < 4; t++) {
      digitalWrite(pins[A[g]-1], T[t][0]);
      digitalWrite(pins[B[g]-1], T[t][1]);
      delay(3);
      if (digitalRead(pins[Y[g]-1]) != T[t][2]) return false;
    }
  }
  return true;
}

bool test4011() {
  //vcc -> 16
  //gnd -> 7
  int A[4] = {1, 5, 10, 14};
  int B[4] = {2, 6, 11, 15}; 
  int Y[4] = {3, 4, 12, 13}; 

  // NAND truth table: A, B, Y
  int T[4][3] = {
    {0, 0, 1},
    {0, 1, 1},
    {1, 0, 1},
    {1, 1, 0}
  };

  for (int g = 0; g < 4; g++) {
    pinMode(pins[A[g]-1], OUTPUT);
    pinMode(pins[B[g]-1], OUTPUT);
    pinMode(pins[Y[g]-1], INPUT);

    for (int t = 0; t < 4; t++) {
      digitalWrite(pins[A[g]-1], T[t][0]);
      digitalWrite(pins[B[g]-1], T[t][1]);
      delay(3);
      if (digitalRead(pins[Y[g]-1]) != T[t][2]) return false;
    }
  }
  return true;
}

bool test4013() {
  //vcc -> 16
  //gnd -> 7
  // Flip-flop 1 pins
  int D[2]   = {5, 11};    // D inputs
  int CLK[2] = {3, 13};    // Clock inputs
  int Q[2]   = {1, 15};    // Q outputs
  int nQ[2]  = {2, 14};    // ~Q outputs
  int SET[2] = {6, 10};  // SET pins
  int RESET[2] = {4, 12}; // RESET pins

  for (int f = 0; f < 2; f++) {
    // Configure pins
    pinMode(D[f]-1, OUTPUT);
    pinMode(CLK[f]-1, OUTPUT);
    pinMode(SET[f]-1, OUTPUT);
    pinMode(RESET[f]-1, OUTPUT);
    pinMode(Q[f]-1, INPUT);
    pinMode(nQ[f]-1, INPUT);

    // Reset flip-flop
    digitalWrite(RESET[f]-1, HIGH);
    digitalWrite(SET[f]-1, LOW);
    delay(3);
    digitalWrite(RESET[f]-1, LOW);
    delay(3);
    if (digitalRead(Q[f]-1) != LOW || digitalRead(nQ[f]-1) != HIGH) return false;

    // Set flip-flop
    digitalWrite(SET[f]-1, HIGH);
    delay(3);
    digitalWrite(SET[f]-1, LOW);
    delay(3);
    if (digitalRead(Q[f]-1) != HIGH || digitalRead(nQ[f]-1) != LOW) return false;

    // Test D=1, CLK pulse
    digitalWrite(D[f]-1, HIGH);
    digitalWrite(CLK[f]-1, HIGH);
    delay(3);
    digitalWrite(CLK[f]-1, LOW);
    delay(3);
    if (digitalRead(Q[f]-1) != HIGH) return false;

    // Test D=0, CLK pulse
    digitalWrite(D[f]-1, LOW);
    digitalWrite(CLK[f]-1, HIGH);
    delay(3);
    digitalWrite(CLK[f]-1, LOW);
    delay(3);
    if (digitalRead(Q[f]-1) != LOW) return false;
  }

  return true;
}

bool test4017() {
  //vcc -> 16
  //gnd -> 8
  int CLK = 14;         // Clock pin (Arduino pin connected to 4017 CLK)
  int RESET = 15;       // Reset pin (Arduino pin connected to 4017 RESET)
  int Q[10] = {3,2,4,7,10,1,5,6,9,11};  // Outputs Q0 to Q9

  pinMode(CLK, OUTPUT);
  pinMode(RESET, OUTPUT);
  for (int i = 0; i < 10; i++) pinMode(Q[i]-1, INPUT);

  // Reset the counter
  digitalWrite(RESET, HIGH);
  delay(3);
  digitalWrite(RESET, LOW);
  delay(3);

  // Clock through all 10 outputs
  for (int step = 0; step < 10; step++) {
    // Pulse the clock
    digitalWrite(CLK, HIGH);
    delay(3);
    digitalWrite(CLK, LOW);
    delay(3);

    // Verify only the expected output is HIGH
    for (int i = 0; i < 10; i++) {
      if (i == step) {
        if (digitalRead(Q[i]-1) != HIGH) return false;
      } else {
        if (digitalRead(Q[i]-1) != LOW) return false;
      }
    }
  }

  return true;
}

bool test4020() {
  //vcc -> 16
  //gnd -> 8
  int CLK = 10;        // Clock pin connected to 4020 CLK
  int RESET = 11;      // Reset pin connected to 4020 RESET
  int Q[14] = {9,7,5,4,6,13,12,14,15,1,2,3}; // Outputs Q1-Q14

  pinMode(CLK, OUTPUT);
  pinMode(RESET, OUTPUT);
  for (int i = 0; i < 14; i++) pinMode(Q[i]-1, INPUT);

  // Reset counter
  digitalWrite(RESET, HIGH);
  delay(3);
  digitalWrite(RESET, LOW);
  delay(3);

  // Clock through a few counts (for testing)
  // Here we check first 16 counts (0-15)
  for (int count = 0; count < 16; count++) {
    // Pulse the clock
    if (count > 0) {  // Skip first count = 0, already reset
      digitalWrite(CLK, HIGH);
      delay(3);
      digitalWrite(CLK, LOW);
      delay(3);
    }

    // Check outputs match binary count
    for (int bit = 0; bit < 14; bit++) {
      int expected = (count >> bit) & 1;
      if (digitalRead(Q[bit]-1) != expected) return false;
    }
  }

  return true;
}

bool test4050() {
  //vcc -> 1
  //gnd -> 8
  int IN[6]  = {3,5,7,9,11,14};   // Input pins of the 4050
  int OUT[6] = {2,4,6,10,12,15}; // Corresponding output pins

  // Truth table for buffer: input -> output
  int T[2] = {0, 1}; // Test both LOW and HIGH

  for (int ch = 0; ch < 6; ch++) {
    pinMode(IN[ch]-1, OUTPUT);
    pinMode(OUT[ch]-1, INPUT);

    for (int t = 0; t < 2; t++) {
      digitalWrite(IN[ch]-1, T[t]);
      delay(3);  // Allow signal to settle
      if (digitalRead(OUT[ch]-1) != T[t]) return false;
    }
  }

  return true;
}

bool test4066() {
  //vcc -> 16
  //gnd -> 7
  int A[4] = {1, 3, 10, 12}; // Switch terminal A
  int B[4] = {2, 4, 11, 13}; // Switch terminal B
  int C[4] = {15, 5, 6, 14}; // Control pins

  for (int sw = 0; sw < 4; sw++) {
    pinMode(A[sw]-1, OUTPUT);
    pinMode(B[sw]-1, INPUT);
    pinMode(C[sw]-1, OUTPUT);

    // Test switch OFF (control LOW)
    digitalWrite(C[sw]-1, LOW);
    digitalWrite(A[sw]-1, HIGH);
    delay(3);
    if (digitalRead(B[sw]-1) != LOW) return false; // Should be disconnected

    digitalWrite(A[sw]-1, LOW);
    delay(3);
    if (digitalRead(B[sw]-1) != LOW) return false;

    // Test switch ON (control HIGH)
    digitalWrite(C[sw]-1, HIGH);
    digitalWrite(A[sw]-1, HIGH);
    delay(3);
    if (digitalRead(B[sw]-1) != HIGH) return false;

    digitalWrite(A[sw]-1, LOW);
    delay(3);
    if (digitalRead(B[sw]-1) != LOW) return false;
  }

  return true;
}

bool test4070() {
  //vcc -> 16
  //gnd -> 7
  int A[4] = {1, 5, 10, 14};   // Input A pins for each XOR gate
  int B[4] = {2, 6, 11, 15};  // Input B pins for each XOR gate
  int Y[4] = {3, 4, 12, 13};   // Output pins for each XOR gate

  // XOR truth table: A, B, Y
  int T[4][3] = {
    {0, 0, 0},
    {0, 1, 1},
    {1, 0, 1},
    {1, 1, 0}
  };

  for (int g = 0; g < 4; g++) {
    pinMode(A[g]-1, OUTPUT);
    pinMode(B[g]-1, OUTPUT);
    pinMode(Y[g]-1, INPUT);

    for (int t = 0; t < 4; t++) {
      digitalWrite(A[g]-1, T[t][0]);
      digitalWrite(B[g]-1, T[t][1]);
      delay(3); // Allow signal to settle
      if (digitalRead(Y[g]-1) != T[t][2]) return false;
    }
  }

  return true;
}

bool test4071() {
  //vcc -> 16
  //gnd -> 7
  int A[4] = {1, 5, 10, 14};   // Input A pins for each OR gate
  int B[4] = {2, 6, 11, 15};  // Input B pins for each OR gate
  int Y[4] = {3, 4, 12, 13};   // Output pins for each OR gate

  // OR truth table: A, B, Y
  int T[4][3] = {
    {0, 0, 0},
    {0, 1, 1},
    {1, 0, 1},
    {1, 1, 1}
  };

  for (int g = 0; g < 4; g++) {
    pinMode(A[g]-1, OUTPUT);
    pinMode(B[g]-1, OUTPUT);
    pinMode(Y[g]-1, INPUT);

    for (int t = 0; t < 4; t++) {
      digitalWrite(A[g]-1, T[t][0]);
      digitalWrite(B[g]-1, T[t][1]);
      delay(3); // Allow signal to settle
      if (digitalRead(Y[g]-1) != T[t][2]) return false;
    }
  }

  return true;
}

bool test4081() {
  //vcc -> 16
  //gnd -> 7
  int A[4] = {1, 5, 10, 14};   // Input A pins for each AND gate
  int B[4] = {2, 6, 11, 15};  // Input B pins for each AND gate
  int Y[4] = {3, 4, 12, 13};   // Output pins for each AND gate

  // AND truth table: A, B, Y
  int T[4][3] = {
    {0, 0, 0},
    {0, 1, 0},
    {1, 0, 0},
    {1, 1, 1}
  };

  for (int g = 0; g < 4; g++) {
    pinMode(A[g]-1, OUTPUT);
    pinMode(B[g]-1, OUTPUT);
    pinMode(Y[g]-1, INPUT);

    for (int t = 0; t < 4; t++) {
      digitalWrite(A[g]-1, T[t][0]);
      digitalWrite(B[g]-1, T[t][1]);
      delay(3); // Allow signal to settle
      if (digitalRead(Y[g]-1) != T[t][2]) return false;
    }
  }

  return true;
}

bool test4051() {
  //vcc -> 16
  //gnd -> 8
  int S0 = 11;  // Control pin 0
  int S1 = 10;  // Control pin 1
  int S2 = 9;  // Control pin 2
  int IN = 6;  // Input signal pin
  int OUT[8] = {13,14,15,12,1,5,2,4}; // Output pins for channels Y0-Y7

  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(IN, OUTPUT);
  for (int i = 0; i < 8; i++) pinMode(OUT[i]-1, INPUT);

  // Test each channel
  for (int ch = 0; ch < 8; ch++) {
    // Set control pins
    digitalWrite(S0, ch & 0x01);
    digitalWrite(S1, (ch >> 1) & 0x01);
    digitalWrite(S2, (ch >> 2) & 0x01);

    // Set input HIGH and check output
    digitalWrite(IN, HIGH);
    delay(3);
    for (int i = 0; i < 8; i++) {
      if (i == ch) {
        if (digitalRead(OUT[i]-1) != HIGH) return false;
      } else {
        if (digitalRead(OUT[i]-1) != LOW) return false;
      }
    }

    // Set input LOW and check output
    digitalWrite(IN, LOW);
    delay(3);
    for (int i = 0; i < 8; i++) {
      if (digitalRead(OUT[i]-1) != LOW) return false;
    }
  }

  return true;
}

bool test4052() {
  //vcc -> 16
  //gnd -> 8
  int S0 = 10;  // Select pin 0
  int S1 = 9;  // Select pin 1

  int IN_A = 13;   // Input for mux A
  int IN_B = 3;   // Input for mux B

  int OUT_A[4] = {12,14,15,11};   // Outputs for mux A
  int OUT_B[4] = {1,5,2,4}; // Outputs for mux B

  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(IN_A, OUTPUT);
  pinMode(IN_B, OUTPUT);

  for (int i = 0; i < 4; i++) {
    pinMode(OUT_A[i]-1, INPUT);
    pinMode(OUT_B[i]-1, INPUT);
  }

  // Test each channel
  for (int ch = 0; ch < 4; ch++) {
    // Set select pins
    digitalWrite(S0, ch & 0x01);
    digitalWrite(S1, (ch >> 1) & 0x01);

    // Set input HIGH
    digitalWrite(IN_A, HIGH);
    digitalWrite(IN_B, HIGH);
    delay(3);

    // Check outputs for mux A
    for (int i = 0; i < 4; i++) {
      if (i == ch) {
        if (digitalRead(OUT_A[i]-1) != HIGH) return false;
        if (digitalRead(OUT_B[i]-1) != HIGH) return false;
      } else {
        if (digitalRead(OUT_A[i]-1) != LOW) return false;
        if (digitalRead(OUT_B[i]-1) != LOW) return false;
      }
    }

    // Set input LOW
    digitalWrite(IN_A, LOW);
    digitalWrite(IN_B, LOW);
    delay(3);
    for (int i = 0; i < 4; i++) {
      if (digitalRead(OUT_A[i]-1) != LOW) return false;
      if (digitalRead(OUT_B[i]-1) != LOW) return false;
    }
  }

  return true;
}

bool test4053() {
  //vcc -> 16
  //gnd -> 8
  // Control pins for the 3 switches
  int S[3] = {11, 10, 9};  

  // Inputs for each switch
  int IN[3] = {14,15,4};  

  // Outputs for each switch (2 outputs per switch)
  int OUT[3][2] = {
    {12,13},   // Switch 1 outputs
    {2,1}, // Switch 2 outputs
    {5,3}  // Switch 3 outputs
  };

  // Configure pins
  for (int i = 0; i < 3; i++) {
    pinMode(S[i], OUTPUT);
    pinMode(IN[i], OUTPUT);
    for (int j = 0; j < 2; j++) pinMode(OUT[i][j]-1, INPUT);
  }

  // Test each switch
  for (int sw = 0; sw < 3; sw++) {
    for (int ch = 0; ch < 2; ch++) {
      // Set control pin to select the channel
      digitalWrite(S[sw], ch);
      
      // Test HIGH input
      digitalWrite(IN[sw], HIGH);
      delay(3);
      for (int j = 0; j < 2; j++) {
        if (j == ch) {
          if (digitalRead(OUT[sw][j]-1) != HIGH) return false;
        } else {
          if (digitalRead(OUT[sw][j]-1) != LOW) return false;
        }
      }

      // Test LOW input
      digitalWrite(IN[sw], LOW);
      delay(3);
      for (int j = 0; j < 2; j++) {
        if (digitalRead(OUT[sw][j]-1) != LOW) return false;
      }
    }
  }

  return true;
}

bool test74HC595() {
  //vcc -> 16
  //gnd -> 8
  int DS = 14;      // Serial data input
  int SH_CP = 11;   // Shift clock
  int ST_CP = 12;   // Latch clock

  int Q[8] = {15,1,2,3,4,5,6,7}; // Output pins connected to Arduino

  // Configure pins
  pinMode(DS, OUTPUT);
  pinMode(SH_CP, OUTPUT);
  pinMode(ST_CP, OUTPUT);
  for (int i = 0; i < 8; i++) pinMode(Q[i]-1, INPUT);

  // Test each output individually (one HIGH at a time)
  for (int bit = 0; bit < 8; bit++) {
    // Shift bits into register
    for (int i = 7; i >= 0; i--) {
      digitalWrite(DS, (bit == i) ? HIGH : LOW);
      digitalWrite(SH_CP, HIGH);
      delay(1);
      digitalWrite(SH_CP, LOW);
      delay(1);
    }

    // Latch outputs
    digitalWrite(ST_CP, HIGH);
    delay(2);
    digitalWrite(ST_CP, LOW);
    delay(2);

    // Verify outputs
    for (int i = 0; i < 8; i++) {
      int expected = (i == bit) ? HIGH : LOW;
      if (digitalRead(Q[i]-1) != expected) return false;
    }
  }

  return true;
}

bool test74HC165() {
  //vcc -> 16
  //gnd -> 8
  int PL = 1;      // Parallel load (active LOW)
  int CP = 2;      // Clock
  int QH = 9;      // Serial output
  int CLK_INH = 5; // Clock inhibit (tie LOW for normal operation)

  int IN[8] = {11,12,13,14,3,4,5,6}; // Arduino pins connected to parallel inputs

  // Configure pins
  pinMode(PL, OUTPUT);
  pinMode(CP, OUTPUT);
  pinMode(CLK_INH, OUTPUT);
  pinMode(QH, INPUT);
  for (int i = 0; i < 8; i++) pinMode(IN[i]-1, OUTPUT);

  digitalWrite(CLK_INH, LOW); // Enable clock

  // Test each input pattern (one HIGH at a time)
  for (int bit = 0; bit < 8; bit++) {
    // Set parallel inputs
    for (int i = 0; i < 8; i++) {
      digitalWrite(IN[i]-1, (i == bit) ? HIGH : LOW);
    }

    // Load parallel inputs
    digitalWrite(PL, LOW);
    delay(2);
    digitalWrite(PL, HIGH);
    delay(2);

    // Shift out and verify
    for (int i = 0; i < 8; i++) {
      digitalWrite(CP, HIGH);
      delay(1);
      digitalWrite(CP, LOW);
      delay(1);

      int expected = (7-i == bit) ? HIGH : LOW; // MSB first
      if (digitalRead(QH) != expected) return false;
    }
  }

  return true;
}

bool test74HC164() {
  //vcc -> 16
  //gnd -> 7
  int A = 1;     // Serial data input A
  int B = 2;     // Serial data input B (tie LOW for normal operation)
  int CP = 8;    // Clock

  int Q[8] = {3,4,5,6,12,13,14,15}; // Outputs Q0-Q7

  // Configure pins
  pinMode(A, OUTPUT);
  pinMode(B, OUTPUT);
  pinMode(CP, OUTPUT);
  for (int i = 0; i < 8; i++) pinMode(Q[i]-1, INPUT);

  digitalWrite(B, LOW); // tie B LOW for normal operation

  // Test each output individually (one HIGH at a time)
  for (int bit = 0; bit < 8; bit++) {
    // Shift in bits
    for (int i = 7; i >= 0; i--) {
      digitalWrite(A, (i == bit) ? HIGH : LOW);
      digitalWrite(CP, HIGH);
      delay(1);
      digitalWrite(CP, LOW);
      delay(1);
    }

    // Verify outputs
    for (int i = 0; i < 8; i++) {
      int expected = (i == bit) ? HIGH : LOW;
      if (digitalRead(Q[i]-1) != expected) return false;
    }
  }

  return true;
}

void startup() {
  int colors[5] = {ST77XX_RED, ST77XX_MAGENTA, ST77XX_BLUE};
  tft.fillScreen(ST77XX_BLACK);  // Clear screen first

  // Draw sliding color bars
  for(int i = 0; i < 3; i++) {
    for(int y = 0; y <= 128; y += 2) { // step of 2 for smoother/faster animation
      tft.drawFastHLine(0, y, 160, colors[i]);
      delay(1); // smoother animation
      // Draw text centered after bars
      tft.setCursor(10, 50);
      tft.setTextSize(2);
      tft.setTextColor(ST77XX_WHITE);
      tft.println("COMPONENTS");
      tft.setCursor(10, 70);
      tft.println("TESTER");
    }
  }


  delay(1000); // small pause before beep
  beep(2000, 100);
  showMenu();
}