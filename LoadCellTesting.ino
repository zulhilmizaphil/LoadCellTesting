#define BLYNK_TEMPLATE_ID   "TMPL6c4FUwVEf"
#define BLYNK_TEMPLATE_NAME "LoadCellTesting"
#define BLYNK_AUTH_TOKEN    "3WXIJ6iAgaGWH2BQotEj5iZEGxs2mrI4"
#define BLYNK_PRINT Serial
#define EEPROM_SIZE 128

#define ADDR_MAGIC       0
#define MAGIC_VALUE      0xC0A1BEEF

#define ADDR_CAL_A       4
#define ADDR_CAL_B       8
#define ADDR_CAL_C       12
#define ADDR_CALMASS_A   16
#define ADDR_CALMASS_B   20
#define ADDR_CALMASS_C   24
#define ADDR_TARE_A      28
#define ADDR_TARE_B      32
#define ADDR_TARE_C      36

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <HX711_ADC.h>
#include <EEPROM.h>
#include <math.h>

char ssid[] = "JUMI04@2.4G";
char pass[] = "JUMI0104";

const int DT_A = 19, SCK_A = 18;
const int DT_B = 23, SCK_B = 22;
const int DT_C = 17, SCK_C = 16;

HX711_ADC LC_A(DT_A, SCK_A);
HX711_ADC LC_B(DT_B, SCK_B);
HX711_ADC LC_C(DT_C, SCK_C);

BlynkTimer timer;

const float STABLE_BAND_G = 15.0f;
const int   STABLE_SAMPLES = 4;

float calA = 1.0f, calB = 1.0f, calC = 1.0f;
float itemA = 96.0f, itemB = 42.0f, itemC = 36.0f;
float calMassA = 0.0f, calMassB = 0.0f, calMassC = 0.0f;
int thA = 3, thB = 3, thC = 3;

bool tareReqA = false, tareReqB = false, tareReqC = false;
bool isTaringA = false, isTaringB = false, isTaringC = false;

float lastA = 0, lastB = 0, lastC = 0;
int stableCountA = 0, stableCountB = 0, stableCountC = 0;

void statusA(const char* msg){ Blynk.virtualWrite(V8, msg); Serial.print("[A] "); Serial.println(msg); }
void statusB(const char* msg){ Blynk.virtualWrite(V19, msg); Serial.print("[B] "); Serial.println(msg); }
void statusC(const char* msg){ Blynk.virtualWrite(V30, msg); Serial.print("[C] "); Serial.println(msg); }

int calcQty(float netWeight_g, float itemWeight_g) {
  if (netWeight_g < itemWeight_g * 0.3f) return 0;
  float ratio = netWeight_g / itemWeight_g;
  int q = (int)floor(ratio + 0.15f);
  if (q < 0) q = 0;
  return q;
}

BLYNK_CONNECTED() {
  statusA("✅ Connected");
  statusB("✅ Connected");
  statusC("✅ Connected");

  Blynk.virtualWrite(V4, itemA);
  Blynk.virtualWrite(V5, calMassA);
  Blynk.virtualWrite(V7, thA);

  Blynk.virtualWrite(V14, itemB);
  Blynk.virtualWrite(V15, calMassB);
  Blynk.virtualWrite(V17, thB);

  Blynk.virtualWrite(V25, itemC);
  Blynk.virtualWrite(V26, calMassC);
  Blynk.virtualWrite(V28, thC);
}

BLYNK_WRITE(V3) { if (param.asInt() == 1) tareReqA = true; }
BLYNK_WRITE(V4) { itemA = param.asFloat(); }
BLYNK_WRITE(V5) {
  calMassA = roundf(param.asFloat());
  EEPROM.put(ADDR_CALMASS_A, calMassA);
  EEPROM.commit();
  statusA("✅ CalMass A saved");
}

BLYNK_WRITE(V6) {
  if (param.asInt() != 1) return;
  if (calMassA < 50) { statusA("❌ Cal mass too small"); return; }
  statusA("Calibrating...");
  LC_A.refreshDataSet();
  float newCal = LC_A.getNewCalibration(calMassA);
  if (!isfinite(newCal) || newCal == 0.0f) { statusA("❌ Calibration failed"); return; }
  calA = newCal;
  LC_A.setCalFactor(calA);
  EEPROM.put(ADDR_CAL_A, calA);
  EEPROM.commit();
  statusA("✅ Calibration saved");
}
BLYNK_WRITE(V7) { thA = param.asInt(); }

BLYNK_WRITE(V13) { if (param.asInt() == 1) tareReqB = true; }
BLYNK_WRITE(V14) { itemB = param.asFloat(); }
BLYNK_WRITE(V15) {
  calMassB = roundf(param.asFloat());
  EEPROM.put(ADDR_CALMASS_B, calMassB);
  EEPROM.commit();
  statusB("✅ CalMass B saved");
}

BLYNK_WRITE(V16) {
  if (param.asInt() != 1) return;
  if (calMassB < 50) { statusB("❌ Cal mass too small"); return; }
  statusB("Calibrating...");
  LC_B.refreshDataSet();
  float newCal = LC_B.getNewCalibration(calMassB);
  if (!isfinite(newCal) || newCal == 0.0f) { statusB("❌ Calibration failed"); return; }
  calB = newCal;
  LC_B.setCalFactor(calB);
  EEPROM.put(ADDR_CAL_B, calB);
  EEPROM.commit();
  statusB("✅ Calibration saved");
}
BLYNK_WRITE(V17) { thB = param.asInt(); }

BLYNK_WRITE(V24) { if (param.asInt() == 1) tareReqC = true; }
BLYNK_WRITE(V25) { itemC = param.asFloat(); }
BLYNK_WRITE(V26) {
  calMassC = roundf(param.asFloat());
  EEPROM.put(ADDR_CALMASS_C, calMassC);
  EEPROM.commit();
  statusC("✅ CalMass C saved");
}

BLYNK_WRITE(V27) {
  if (param.asInt() != 1) return;
  if (calMassC < 50) { statusC("❌ Cal mass too small"); return; }
  statusC("Calibrating...");
  LC_C.refreshDataSet();
  float newCal = LC_C.getNewCalibration(calMassC);
  if (!isfinite(newCal) || newCal == 0.0f) { statusC("❌ Calibration failed"); return; }
  calC = newCal;
  LC_C.setCalFactor(calC);
  EEPROM.put(ADDR_CAL_C, calC);
  EEPROM.commit();
  statusC("✅ Calibration saved");
}
BLYNK_WRITE(V28) { thC = param.asInt(); }

void sendOne(HX711_ADC &lc,
             bool &tareReq, bool &isTaring,
             float &last, int &stableCount,
             float itemW, int th,
             int vWeight, int vQty, int vLow,
             void (*statusFn)(const char*)) {

  if (lc.update()) {
    float w = lc.getData();

    static float smoothA = 0, smoothB = 0, smoothC = 0;
    float &smooth = (&lc == &LC_A) ? smoothA : (&lc == &LC_B) ? smoothB : smoothC;

    smooth = 0.8f * smooth + 0.2f * w;

    if (smooth < 0) smooth = 0;
    if (smooth > 1200) smooth = 1200;

    if (fabs(smooth - last) <= STABLE_BAND_G) stableCount++;
    else stableCount = 0;
    last = smooth;

    bool ok = (stableCount >= STABLE_SAMPLES);

    if (!isTaring && ok) {
      int qty = calcQty(smooth, itemW);
      int low = (qty <= th) ? 1 : 0;

      Blynk.virtualWrite(vWeight, smooth);
      Blynk.virtualWrite(vQty, qty);
      Blynk.virtualWrite(vLow, low);
    }
  }

  if (tareReq) {
    tareReq = false;
    isTaring = true;
    stableCount = 0;
    lc.tareNoDelay();
    statusFn("Taring...");
  }

  if (lc.getTareStatus()) {
      isTaring = false;
      statusFn("✅ Tare complete");
  }
}

void sendAll() {
  sendOne(LC_A, tareReqA, isTaringA, lastA, stableCountA, itemA, thA, V0, V1, V2, statusA);
  sendOne(LC_B, tareReqB, isTaringB, lastB, stableCountB, itemB, thB, V10, V11, V12, statusB);
  sendOne(LC_C, tareReqC, isTaringC, lastC, stableCountC, itemC, thC, V20, V21, V22, statusC);
}

void setup() {
  Serial.begin(115200);
  delay(100);

  EEPROM.begin(EEPROM_SIZE);

  EEPROM.get(ADDR_CALMASS_A, calMassA);
  EEPROM.get(ADDR_CALMASS_B, calMassB);
  EEPROM.get(ADDR_CALMASS_C, calMassC);

  EEPROM.get(ADDR_CAL_A, calA);
  EEPROM.get(ADDR_CAL_B, calB);
  EEPROM.get(ADDR_CAL_C, calC);

  if (!isfinite(calMassA) || calMassA < 0) calMassA = 0;
  if (!isfinite(calMassB) || calMassB < 0) calMassB = 0;
  if (!isfinite(calMassC) || calMassC < 0) calMassC = 0;

  if (!isfinite(calA) || calA == 0) calA = 1.0f;
  if (!isfinite(calB) || calB == 0) calB = 1.0f;
  if (!isfinite(calC) || calC == 0) calC = 1.0f;

  LC_A.begin();
  LC_B.begin();
  LC_C.begin();

  LC_A.start(2000, false);
  LC_B.start(2000, false);
  LC_C.start(2000, false);

  LC_A.setCalFactor(calA);
  LC_B.setCalFactor(calB);
  LC_C.setCalFactor(calC);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(300L, sendAll);

  statusA("Ready - press TARE");
  statusB("Ready - press TARE");
  statusC("Ready - press TARE");
}

void loop() {
  Blynk.run();
  timer.run();
}