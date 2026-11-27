/* ============================================================
   WiFi + MQTT implementation.
   - WiFi reconnect: exponential backoff 2 s -> 60 s, non-blocking.
   - MQTT: PubSubClient, QoS 1 publishes, unique msg_id per record.
   ============================================================ */
#include <WiFi.h>
#include <PubSubClient.h>
#include "wifi_mqtt.h"

/* secrets.h: copy secrets.h.example. The __has_include guard keeps the
 * sketch compilable (with dead credentials) before you create it. */
#if __has_include("secrets.h")
#include "secrets.h"
#else
#warning "secrets.h missing - copy secrets.h.example to secrets.h"
#define WIFI_SSID   "SSID"
#define WIFI_PASS   "PASS"
#define MQTT_HOST   "broker"
#define MQTT_PORT   1883
#define MQTT_USER   ""
#define MQTT_PASS   ""
#define MQTT_TOPIC  "aq/node/A/records"
#endif

#define WIFI_BACKOFF_MIN_MS   2000UL
#define WIFI_BACKOFF_MAX_MS  60000UL
#define MQTT_KEEPALIVE_S        30
#define MQTT_SOCKET_TIMEOUT_S   10

static WiFiClient   wifiClient;
static PubSubClient mqtt(wifiClient);
static char clientId[40] = "";
static uint32_t wifiBackoffMs = WIFI_BACKOFF_MIN_MS;
static uint32_t nextWifiTryMs = 0;
static uint32_t msgSeq = 0;
static uint32_t bootCounter = 0;

static bool wifi_up(void) { return WiFi.status() == WL_CONNECTED; }

/* ---------------- WiFi ---------------- */
static void wifi_try_connect(void) {
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);            /* latency for MQTT acks */
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  uint32_t t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 8000) delay(100);
  if (wifi_up()) {
    wifiBackoffMs = WIFI_BACKOFF_MIN_MS;      /* reset backoff on success */
    Serial.printf("[wifi] connected RSSI=%d IP=%s\n", WiFi.RSSI(),
                  WiFi.localIP().toString().c_str());
  }
}

/* ---------------- MQTT ---------------- */
static void mqtt_connect(void) {
  if (mqtt.connect(clientId, MQTT_USER, MQTT_PASS)) {
    Serial.printf("[mqtt] connected as %s topic=%s\n", clientId, MQTT_TOPIC);
  } else {
    Serial.printf("[mqtt] connect failed rc=%d\n", mqtt.state());
  }
}

bool wifi_mqtt_begin(const char *client_id) {
  snprintf(clientId, sizeof(clientId), "%s", client_id);
  WiFi.persistent(false);
  wifi_try_connect();
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setKeepAlive(MQTT_KEEPALIVE_S);
  mqtt.setSocketTimeout(MQTT_SOCKET_TIMEOUT_S);
  if (wifi_up()) mqtt_connect();
  return mqtt.connected();
}

bool wifi_mqtt_connect_loop(void) {
  /* MQTT-level reconnect first (WiFi already up) */
  if (wifi_up() && !mqtt.connected()) mqtt_connect();

  /* WiFi-level reconnect with backoff */
  if (!wifi_up() && millis() >= nextWifiTryMs) {
    Serial.printf("[wifi] retrying in %lu ms\n", wifiBackoffMs);
    wifi_try_connect();
    nextWifiTryMs = millis() + wifiBackoffMs;
    wifiBackoffMs = wifiBackoffMs * 2;
    if (wifiBackoffMs > WIFI_BACKOFF_MAX_MS) wifiBackoffMs = WIFI_BACKOFF_MAX_MS;
  }
  return mqtt.connected();
}

bool wifi_mqtt_connected(void) { return mqtt.connected(); }
void wifi_mqtt_loop(void)       { mqtt.loop(); }
int  wifi_rssi_dbm(void)        { return wifi_up() ? WiFi.RSSI() : 0; }

void wifi_mqtt_set_boot_counter(uint32_t boots) { bootCounter = boots; }

bool wifi_mqtt_publish_record(const char *csv_line, uint32_t buffer_depth) {
  if (!mqtt.connected()) return false;
  char payload[520];
  snprintf(payload, sizeof(payload),
           "{\"msg_id\":\"%s-%lu-%lu\",\"buffer_depth\":%lu,\"rec\":\"%s\"}",
           clientId, (unsigned long)bootCounter,
           (unsigned long)++msgSeq, (unsigned long)buffer_depth, csv_line);
  /* Extended PubSubClient signature: (topic, qos, retain, payload, len).
   * qos=1 -> PubSubClient assigns a fresh in-flight packet id per message
   * (that is the protocol-level unique message id; no manual mid needed). */
  return mqtt.publish(MQTT_TOPIC, 1, false, payload, strlen(payload));
}
