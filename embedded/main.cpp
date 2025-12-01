#include <WiFi.h>
#include <WebSocketsServer.h>
#include <TJpg_Decoder.h>
#include <TFT_eSPI.h>
#include <esp_timer.h>

#define SERIAL_BAUD_SPEED 115200

// ------- Wi-Fi ----------
const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

const uint16_t WEBSOCKET_PORT = 81;

// ------- Display ----------
TFT_eSPI tft = TFT_eSPI();
#define IMG_W 240
#define IMG_H 240
#define JPEG_BUFFER_SIZE  50 * 1024 // 50 kB max por frame

// ------- WebSocket ------
WebSocketsServer webSocket(WEBSOCKET_PORT);

// ------- PSRAM buffer -------
uint8_t *jpegBuf = nullptr;
uint32_t jpegLen   = 0;

/* ---------- alocate buffer on PSRAM ---------- */
void psramSetup() {
  jpegBuf = (uint8_t *)heap_caps_malloc(JPEG_BUFFER_SIZE, MALLOC_CAP_SPIRAM);
  if (!jpegBuf) { Serial.println("PSRAM fail"); while (1); }
  Serial.printf("PSRAM OK - [%u] allocated", JPEG_BUFFER_SIZE);
}

/* ---------- Wifi and display setup ---------- */
void wifiSetup() {
  tft.begin();
  tft.setRotation(0); // display rotation (0 - 3)

  // --- connecting to wifi ---
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.drawString("Wi-Fi...", 70, 100);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print('.'); }
  
  // --- wifi connected ---
  tft.fillScreen(TFT_BLACK);
  tft.drawString("IP:", 70, 90);
  tft.drawString(WiFi.localIP().toString(), 35, 120);
  Serial.print("Connected IP: "); Serial.println(WiFi.localIP());
}

/* ---------- TFT Draw ---------- */
bool tft_output(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t *bitmap) {
  if (y >= tft.height()) return false;

  tft.pushImage(x, y, w, h, bitmap);
  return true;
}

/* ---------- WebSocket ---------- */
struct JpegHeader {
  uint16_t magic;    // 0x4A50
  uint16_t jpegLen;
  uint16_t delayMs;
  uint16_t frameIdx;
} __attribute__((packed));

void onWsEvent(uint8_t num, WStype_t type, uint8_t *payload, size_t len) {
  switch (type) {
    case WStype_DISCONNECTED:
      Serial.printf("[%u] Disconnected\n", num);
      jpegLen = 0;
      break;

    case WStype_BIN:
    {
      if (len < sizeof(JpegHeader)) return;   // incomplete package
      const JpegHeader* h = reinterpret_cast<const JpegHeader*>(payload);
      if (h->magic != 0x4A50) return;         // discard if it doesnt have the identifier 0x4A50
      // get header data
      uint16_t jpegLen = h->jpegLen;
      uint16_t delayMs  = h->delayMs;
      uint16_t frameIdx = h->frameIdx;
      if (jpegLen > JPEG_BUFFER_SIZE) return; // image bigger than buffer

      const uint8_t* jpegData = payload + sizeof(JpegHeader); // position of image data from ws payload
      // copy data to jpeg buffer
      memcpy(jpegBuf, jpegData, jpegLen);
      // Serial.printf("WStype_BIN len(%d)\n", jpegLen); // debug
      // display image
      TJpgDec.drawJpg(0, 0, jpegBuf, jpegLen);
      break;
    }

    default: break;
  }
}

/* ---------- setup ---------- */
void setup() {
  Serial.begin(SERIAL_BAUD_SPEED);
  
  TJpgDec.setJpgScale(1);
  TJpgDec.setSwapBytes(true);
  TJpgDec.setCallback(tft_output);

  psramSetup();
  wifiSetup();

  webSocket.begin();
  webSocket.onEvent(onWsEvent);
}

/* ---------- loop ---------- */
void loop() {
  webSocket.loop();
  // Serial.printf("loop\n"); // debug
}
