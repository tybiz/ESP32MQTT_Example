#include <Arduino.h>
#include <button/button.h>
#include <Preferences.h>
#include <device/device.h>
#include <WIFImanager/WIFImanager.h>
#include <ntp/ntp.h>
#include <WiFi.h>
#include <PubSubClient.h>

Preferences prefs;

// --- MQTT config ---
const char* MQTT_BROKER   = "192.168.4.1";  // your broker IP
const int   MQTT_PORT     = 1883;

WiFiClient   wifiClient;
PubSubClient mqtt(wifiClient);

String getCurrentTime();
void   connectMQTT();
void   mqttPublish(const char* event, const String& payload);

// --- Callback: fires on every incoming message ---
void onMessage(char* topic, byte* payload, unsigned int length) {
    String t = String(topic);
    String msg;
    for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];

    // Ignore messages published by this device
    String ownPrefix = "device/" + String(Device::getInstance().getNumber()) + "/";
    if (t.startsWith(ownPrefix)) return;

    Serial.printf("[MQTT] %s → %s\n", t.c_str(), msg.c_str());

    // --- Route incoming events ---
    if      (t.endsWith("/press"))     Serial.println("  → another device pressed");
    else if (t.endsWith("/release"))   Serial.println("  → another device released");
    else if (t.endsWith("/longpress")) Serial.println("  → another device long-pressed");
}

void setup() {
    Serial.begin(115200);
    while (!Serial) delay(100);

    Device::getInstance();
    wifi_manager::connectSTA("raspwifi", "12345678");
    //ntp::config_local_time();

    Serial.printf("Connecting to MQTT broker %s:%d\n", MQTT_BROKER, MQTT_PORT);
    // MQTT setup
    mqtt.setServer(MQTT_BROKER, MQTT_PORT);
    mqtt.setCallback(onMessage);
    mqtt.setBufferSize(512);
    connectMQTT();

    Serial.println("MQTT connected!");

    // --- Button events ---
    button::getInstance(0)
        .onPress([]() {
            Serial.printf("Device: %d | Pressed!\n", Device::getInstance().getNumber());
            mqttPublish("press", getCurrentTime());
        })
        .onRelease([]() {
            unsigned long held = button::getInstance().getHeldMs();
            Serial.printf("Device: %d | Released after %lu ms\n", Device::getInstance().getNumber(), held);
            mqttPublish("release", String(held) + "ms");
        })
        .onLongPress([]() {
            Serial.printf("Device: %d | Long press!\n", Device::getInstance().getNumber());
            mqttPublish("longpress", getCurrentTime());
        }, 2000);
}

void loop() {
    // Reconnect if dropped
    if (!mqtt.connected()) connectMQTT();

    mqtt.loop();
    button::getInstance().tick();
}

// --- Publish to this device's topic ---
void mqttPublish(const char* event, const String& payload) {
    String topic = "device/" + String(Device::getInstance().getNumber()) + "/" + event;
    mqtt.publish(topic.c_str(), payload.c_str());
    Serial.printf("[MQTT] Published → %s : %s\n", topic.c_str(), payload.c_str());
}

// --- Connect and subscribe to all devices except self ---
void connectMQTT() {
    Serial.println("Getting device number...");
    int devNum = Device::getInstance().getNumber();
    Serial.printf("Got device number: %d\n", devNum);
    String clientId = "esp32-device-" + String(devNum);

    while (!mqtt.connected()) {
        Serial.print("[MQTT] Connecting...");
        if (mqtt.connect(clientId.c_str())) {
            Serial.println(" connected!");

            // Subscribe to ALL device events
            mqtt.subscribe("device/#");
            // Note: PubSubClient doesn't support server-side exclusion filters.
            // Filtering is done in onMessage() by checking the topic prefix.
        } else {
            Serial.printf(" failed (rc=%d), retrying in 5s\n", mqtt.state());
            delay(5000);
        }
    }
}

String getCurrentTime() {
    tm timeInfo{};
    char buffer[30];
    ntp::get_current_time(timeInfo);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeInfo);
    return {buffer};
}