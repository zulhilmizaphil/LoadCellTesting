#define BLYNK_TEMPLATE_ID "TMPLxxxxxx"
#define BLYNK_TEMPLATE_NAME "LoadCellTesting"
#define BLYNK_AUTH_TOKEN "YourAuthTokenHere"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <HX711.h>

// WiFi credentials
char ssid[] = "YourSSID";
char pass[] = "YourPassword";

// HX711 Load Cell Configuration
// Load Cell A (LC_A)
#define LC_A_DT 32
#define LC_A_SCK 33

// Load Cell B (LC_B)
#define LC_B_DT 14
#define LC_B_SCK 12

// Load Cell C (LC_C) - Updated pins
#define LC_C_DT 25
#define LC_C_SCK 26

// HX711 objects
HX711 scale_A;
HX711 scale_B;
HX711 scale_C;

// Calibration factors (adjust these values based on your calibration)
float calibration_factor_A = 420.0;  // Adjust after calibration
float calibration_factor_B = 420.0;  // Adjust after calibration
float calibration_factor_C = 420.0;  // Adjust after calibration

// Variables to store weight readings
float weight_A = 0.0;
float weight_B = 0.0;
float weight_C = 0.0;
float total_weight = 0.0;

// Tare variables
float tare_weight_A = 0.0;
float tare_weight_B = 0.0;
float tare_weight_C = 0.0;

// Reading counter
unsigned long lastReadTime = 0;
const unsigned long READ_INTERVAL = 500;  // Read every 500ms

// Blynk Virtual Pins
#define VPIN_WEIGHT_A V0
#define VPIN_WEIGHT_B V1
#define VPIN_WEIGHT_C V2
#define VPIN_TOTAL_WEIGHT V3
#define VPIN_TARE_A V4
#define VPIN_TARE_B V5
#define VPIN_TARE_C V6
#define VPIN_TARE_ALL V7
#define VPIN_CALIBRATION_A V8
#define VPIN_CALIBRATION_B V9
#define VPIN_CALIBRATION_C V10
#define VPIN_STATUS V11

void setup() {
  Serial.begin(115200);
  delay(100);
  
  Serial.println("\n\nStarting LoadCellTesting...");
  Serial.println("Initializing HX711 load cells...");
  
  // Initialize HX711 scales
  initializeLoadCells();
  
  // Connect to WiFi
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, pass);
  
  int wifi_attempts = 0;
  while (WiFi.status() != WL_CONNECTED && wifi_attempts < 20) {
    delay(500);
    Serial.print(".");
    wifi_attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    
    // Connect to Blynk
    Blynk.config(BLYNK_AUTH_TOKEN);
    Blynk.connect();
  } else {
    Serial.println("\nFailed to connect to WiFi. Operating in offline mode.");
  }
  
  // Perform initial tare
  Serial.println("Performing initial tare...");
  tareAllCells();
  
  Serial.println("Setup complete!");
}

void loop() {
  // Maintain Blynk connection
  if (Blynk.connected()) {
    Blynk.run();
  }
  
  // Read load cells at regular intervals
  if (millis() - lastReadTime >= READ_INTERVAL) {
    lastReadTime = millis();
    readLoadCells();
    updateBlynkDisplay();
    printSerialDebug();
  }
  
  // Handle WiFi reconnection
  if (!Blynk.connected() && WiFi.status() == WL_CONNECTED) {
    Blynk.connect();
  }
}

void initializeLoadCells() {
  // Initialize Load Cell A
  if (!scale_A.begin(LC_A_DT, LC_A_SCK)) {
    Serial.println("ERROR: HX711 A not found!");
  } else {
    Serial.println("HX711 A initialized successfully");
    scale_A.set_scale(calibration_factor_A);
    scale_A.tare();
  }
  
  // Initialize Load Cell B
  if (!scale_B.begin(LC_B_DT, LC_B_SCK)) {
    Serial.println("ERROR: HX711 B not found!");
  } else {
    Serial.println("HX711 B initialized successfully");
    scale_B.set_scale(calibration_factor_B);
    scale_B.tare();
  }
  
  // Initialize Load Cell C
  if (!scale_C.begin(LC_C_DT, LC_C_SCK)) {
    Serial.println("ERROR: HX711 C not found!");
  } else {
    Serial.println("HX711 C initialized successfully");
    scale_C.set_scale(calibration_factor_C);
    scale_C.tare();
  }
}

void readLoadCells() {
  // Read from all load cells with averaging
  if (scale_A.is_ready()) {
    weight_A = scale_A.get_units(5) - tare_weight_A;
    if (weight_A < 0) weight_A = 0;  // Prevent negative readings
  }
  
  if (scale_B.is_ready()) {
    weight_B = scale_B.get_units(5) - tare_weight_B;
    if (weight_B < 0) weight_B = 0;  // Prevent negative readings
  }
  
  if (scale_C.is_ready()) {
    weight_C = scale_C.get_units(5) - tare_weight_C;
    if (weight_C < 0) weight_C = 0;  // Prevent negative readings
  }
  
  // Calculate total weight
  total_weight = weight_A + weight_B + weight_C;
}

void updateBlynkDisplay() {
  if (Blynk.connected()) {
    Blynk.virtualWrite(VPIN_WEIGHT_A, String(weight_A, 2));
    Blynk.virtualWrite(VPIN_WEIGHT_B, String(weight_B, 2));
    Blynk.virtualWrite(VPIN_WEIGHT_C, String(weight_C, 2));
    Blynk.virtualWrite(VPIN_TOTAL_WEIGHT, String(total_weight, 2));
    Blynk.virtualWrite(VPIN_STATUS, "OK");
  }
}

void printSerialDebug() {
  Serial.print("LC_A: ");
  Serial.print(weight_A, 2);
  Serial.print(" kg | LC_B: ");
  Serial.print(weight_B, 2);
  Serial.print(" kg | LC_C: ");
  Serial.print(weight_C, 2);
  Serial.print(" kg | Total: ");
  Serial.print(total_weight, 2);
  Serial.println(" kg");
}

// Blynk Virtual Pin Handlers

// Tare individual load cells
BLYNK_WRITE(VPIN_TARE_A) {
  tareLoadCellA();
  Serial.println("Load Cell A tared");
}

BLYNK_WRITE(VPIN_TARE_B) {
  tareLoadCellB();
  Serial.println("Load Cell B tared");
}

BLYNK_WRITE(VPIN_TARE_C) {
  tareLoadCellC();
  Serial.println("Load Cell C tared");
}

// Tare all load cells
BLYNK_WRITE(VPIN_TARE_ALL) {
  tareAllCells();
  Serial.println("All load cells tared");
  Blynk.virtualWrite(VPIN_STATUS, "All cells tared");
}

// Calibration mode - set scale factors
BLYNK_WRITE(VPIN_CALIBRATION_A) {
  float cal_value = param.asFloat();
  if (cal_value > 0) {
    calibration_factor_A = cal_value;
    scale_A.set_scale(calibration_factor_A);
    Serial.print("LC_A calibration factor set to: ");
    Serial.println(calibration_factor_A);
    Blynk.virtualWrite(VPIN_STATUS, "LC_A calibrated");
  }
}

BLYNK_WRITE(VPIN_CALIBRATION_B) {
  float cal_value = param.asFloat();
  if (cal_value > 0) {
    calibration_factor_B = cal_value;
    scale_B.set_scale(calibration_factor_B);
    Serial.print("LC_B calibration factor set to: ");
    Serial.println(calibration_factor_B);
    Blynk.virtualWrite(VPIN_STATUS, "LC_B calibrated");
  }
}

BLYNK_WRITE(VPIN_CALIBRATION_C) {
  float cal_value = param.asFloat();
  if (cal_value > 0) {
    calibration_factor_C = cal_value;
    scale_C.set_scale(calibration_factor_C);
    Serial.print("LC_C calibration factor set to: ");
    Serial.println(calibration_factor_C);
    Blynk.virtualWrite(VPIN_STATUS, "LC_C calibrated");
  }
}

// Tare functions
void tareLoadCellA() {
  if (scale_A.is_ready()) {
    tare_weight_A = scale_A.get_units(5);
    weight_A = 0;
  }
}

void tareLoadCellB() {
  if (scale_B.is_ready()) {
    tare_weight_B = scale_B.get_units(5);
    weight_B = 0;
  }
}

void tareLoadCellC() {
  if (scale_C.is_ready()) {
    tare_weight_C = scale_C.get_units(5);
    weight_C = 0;
  }
}

void tareAllCells() {
  tareLoadCellA();
  tareLoadCellB();
  tareLoadCellC();
  total_weight = 0;
}
