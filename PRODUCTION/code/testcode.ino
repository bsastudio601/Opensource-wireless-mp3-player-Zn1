
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <BluetoothA2DPSource.h>
#include <string.h>

// =====================================================
// OLED CONFIGURATION
// =====================================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_ADDRESS 0x3C

#define OLED_SDA 21
#define OLED_SCL 22

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// =====================================================
// BLUETOOTH CONFIGURATION
// =====================================================

BluetoothA2DPSource a2dp_source;

#define MAX_DEVICES 20
#define DEVICE_NAME_LENGTH 64

struct BluetoothDevice {
  char name[DEVICE_NAME_LENGTH];
  uint8_t address[6];
  int rssi;
};

BluetoothDevice devices[MAX_DEVICES];

volatile int deviceCount = 0;

bool scanning = true;
bool connected = false;

int selectedDevice = -1;

String connectionStatus = "Starting";

// FIX: Serial command input buffer
String inputCommand = "";

// Scan duration
const unsigned long SCAN_DURATION = 15000;
unsigned long scanStartedAt = 0;

// =====================================================
// AUDIO CALLBACK
// =====================================================

int32_t sendSilence(uint8_t *data, int32_t byteCount) {
  memset(data, 0, byteCount);
  return byteCount;
}

// =====================================================
// BLUETOOTH DEVICE DISCOVERY
// =====================================================

bool deviceFound(
  const char *name,
  esp_bd_addr_t address,
  int rssi
) {
  // Prevent duplicate devices
  for (int i = 0; i < deviceCount; i++) {
    if (memcmp(devices[i].address, address, 6) == 0) {
      return false;
    }
  }

  if (deviceCount >= MAX_DEVICES) {
    return false;
  }

  int index = deviceCount;

  strncpy(
    devices[index].name,
    name,
    DEVICE_NAME_LENGTH - 1
  );

  devices[index].name[DEVICE_NAME_LENGTH - 1] = '\0';

  memcpy(
    devices[index].address,
    address,
    6
  );

  devices[index].rssi = rssi;

  deviceCount++;

  Serial.print("[");
  Serial.print(index);
  Serial.print("] ");

  Serial.print(name);

  Serial.print(" | RSSI: ");
  Serial.println(rssi);

  return false;
}

// =====================================================
// BLUETOOTH CONNECTION CALLBACK
// =====================================================

void connectionChanged(
  esp_a2d_connection_state_t state,
  void *object
) {
  if (state == ESP_A2D_CONNECTION_STATE_CONNECTED) {
    connected = true;
    connectionStatus = "Connected";
  }

  else if (state == ESP_A2D_CONNECTION_STATE_CONNECTING) {
    connected = false;
    connectionStatus = "Connecting";
  }

  else if (state == ESP_A2D_CONNECTION_STATE_DISCONNECTED) {
    connected = false;
    connectionStatus = "Disconnected";
  }

  Serial.print("Bluetooth status: ");
  Serial.println(connectionStatus);
}

// =====================================================
// OLED DISPLAY
// =====================================================

void updateOLED() {
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // CONNECTED SCREEN
  if (connected && selectedDevice >= 0) {
    display.setCursor(0, 0);
    display.println("BT CONNECTED");

    display.setCursor(0, 12);
    display.println(devices[selectedDevice].name);

    display.setCursor(0, 24);
    display.println("A2DP AUDIO");

    display.display();
    return;
  }

  // CONNECTING SCREEN
  if (connectionStatus == "Connecting") {
    display.setCursor(0, 0);
    display.println("CONNECTING...");

    if (selectedDevice >= 0) {
      display.setCursor(0, 12);
      display.println(devices[selectedDevice].name);
    }

    display.display();
    return;
  }

  // SCANNING SCREEN
  if (scanning) {
    display.setCursor(0, 0);
    display.println("SCANNING BLUETOOTH");

    display.setCursor(0, 12);
    display.println("Please wait...");

    display.setCursor(0, 24);
    display.print("Found: ");
    display.print(deviceCount);

    display.display();
    return;
  }

  // SCAN COMPLETE SCREEN
  display.setCursor(0, 0);
  display.print("SCAN COMPLETE: ");
  display.println(deviceCount);

  if (deviceCount == 0) {
    display.setCursor(0, 16);
    display.println("No devices found");
  }

  else {
    // Display first two devices
    for (int i = 0; i < 2 && i < deviceCount; i++) {
      display.setCursor(0, 12 + (i * 10));

      display.print("[");
      display.print(i);
      display.print("] ");

      display.println(devices[i].name);
    }
  }

  display.display();
}

// =====================================================
// SERIAL DEVICE LIST
// =====================================================

void printDeviceList() {
  Serial.println();
  Serial.println("======= BLUETOOTH DEVICES =======");

  if (deviceCount == 0) {
    Serial.println("No devices found.");
  }

  for (int i = 0; i < deviceCount; i++) {
    Serial.print("[");
    Serial.print(i);
    Serial.print("] ");

    Serial.print(devices[i].name);

    Serial.print(" | RSSI: ");
    Serial.println(devices[i].rssi);
  }

  Serial.println("=================================");
}

// =====================================================
// SERIAL HELP
// =====================================================

void printHelp() {
  Serial.println();
  Serial.println("COMMANDS:");
  Serial.println("list          - List discovered devices");
  Serial.println("select <n>    - Connect to device number n");
  Serial.println("status        - Connection status");
  Serial.println("disconnect    - Disconnect Bluetooth");
  Serial.println("help          - Show commands");
  Serial.println();
}

// =====================================================
// SERIAL COMMAND PROCESSING
// =====================================================

void processCommand(String command) {
  command.trim();

  // LIST DEVICES
  if (command == "list") {
    printDeviceList();
  }

  // SELECT DEVICE
  else if (command.startsWith("select ")) {
    if (scanning) {
      Serial.println("Scanning is still running.");
      return;
    }

    String numberText = command.substring(7);
    numberText.trim();

    if (numberText.length() == 0) {
      Serial.println("Enter a device number.");
      return;
    }

    int index = numberText.toInt();

    if (index < 0 || index >= deviceCount) {
      Serial.println("Invalid device number.");
      return;
    }

    selectedDevice = index;
    connected = false;
    connectionStatus = "Connecting";

    Serial.print("Connecting to: ");
    Serial.println(devices[index].name);

    updateOLED();

    bool result = a2dp_source.connect_to(
      devices[index].address
    );

    if (!result) {
      connectionStatus = "Connection failed";
      Serial.println("Connection request failed.");
    }
  }

  // DISCONNECT
  else if (command == "disconnect") {
    a2dp_source.disconnect();

    connected = false;
    connectionStatus = "Disconnected";

    Serial.println("Disconnect requested.");
  }

  // STATUS
  else if (command == "status") {
    Serial.print("Status: ");
    Serial.println(connectionStatus);

    if (selectedDevice >= 0) {
      Serial.print("Device: ");
      Serial.println(devices[selectedDevice].name);
    }
  }

  // HELP
  else if (command == "help") {
    printHelp();
  }

  else if (command.length() > 0) {
    Serial.println("Unknown command. Type help.");
  }

  updateOLED();
}

// =====================================================
// SETUP
// =====================================================

void setup() {
  Serial.begin(115200);

  // OLED
  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(
    SSD1306_SWITCHCAPVCC,
    OLED_ADDRESS
  )) {
    Serial.println("OLED initialization failed!");

    while (true) {
      delay(100);
    }
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);

  display.println("MP3 PLAYER");
  display.println("Initializing...");
  display.display();

  // BLUETOOTH CALLBACKS
  a2dp_source.set_local_name("My MP3 Player");

  a2dp_source.set_data_callback(sendSilence);

  a2dp_source.set_ssid_callback(deviceFound);

  a2dp_source.set_on_connection_state_changed(
    connectionChanged
  );

  a2dp_source.set_volume(80);

  Serial.println();
  Serial.println("================================");
  Serial.println("       ESP32 MP3 PLAYER");
  Serial.println("================================");
  Serial.println("Starting Bluetooth discovery...");
  Serial.println();

  scanStartedAt = millis();

  updateOLED();

  // Start discovery
  a2dp_source.start();

  printHelp();
}

// =====================================================
// MAIN LOOP
// =====================================================

void loop() {

  // STOP DISCOVERY AFTER 15 SECONDS

  if (scanning &&
      millis() - scanStartedAt >= SCAN_DURATION) {

    Serial.println();
    Serial.println("Stopping Bluetooth discovery...");

    a2dp_source.cancel_discovery();

    scanning = false;

    Serial.println();
    Serial.println("========== SCAN COMPLETE ==========");
    Serial.print("Devices found: ");
    Serial.println(deviceCount);
    Serial.println("Type 'list' to see devices.");
    Serial.println("Type 'select <number>' to connect.");
    Serial.println("===================================");

    connectionStatus = "Disconnected";

    updateOLED();
  }

  // SERIAL INPUT

  while (Serial.available()) {
    char character = Serial.read();

    if (character == '\n' || character == '\r') {
      if (inputCommand.length() > 0) {
        processCommand(inputCommand);
        inputCommand = "";
      }
    }

    else {
      if (inputCommand.length() < 80) {
        inputCommand += character;
      }
    }
  }

  // OLED REFRESH

  static unsigned long lastDisplayUpdate = 0;

  if (millis() - lastDisplayUpdate >= 300) {
    lastDisplayUpdate = millis();
    updateOLED();
  }

  delay(10);
}
