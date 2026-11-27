/* ============================================================
   WiFi + MQTT — WiFi STA connect with exponential backoff,
   PubSubClient MQTT (QoS 1) with unique per-message IDs.
   Credentials live in secrets.h (copy from secrets.h.example).
   ============================================================ */
#ifndef WIFI_MQTT_H
#define WIFI_MQTT_H

#include <Arduino.h>
#include <PubSubClient.h>

/* Client id = NODE_ID + "-" + short MAC, set from aq_node.ino */
bool wifi_mqtt_begin(const char *client_id);

/* Non-blocking keepalive + reconnect-with-backoff.
 * Returns true when MQTT is connected (safe to publish). */
bool wifi_mqtt_connect_loop(void);

bool wifi_mqtt_connected(void);
void wifi_mqtt_loop(void);
int  wifi_rssi_dbm(void);            /* WiFi.RSSI() or 0 when down */
void wifi_mqtt_set_boot_counter(uint32_t boots);  /* feeds msg_id */

/* Publish one CSV record. Payload = JSON envelope:
 *   {"msg_id":"A-<boot>-<seq>","buffer_depth":N,"rec":"<csv line>"}
 * QoS 1: PubSubClient assigns a fresh MQTT packet id per message;
 * "msg_id" additionally makes each record uniquely identifiable
 * at the application layer (dedupe + ordering on the broker side).
 * Returns true on successful publish (acked later at QoS1). */
bool wifi_mqtt_publish_record(const char *csv_line, uint32_t buffer_depth);

#endif /* WIFI_MQTT_H */
