/*
 * 2WD Safe Educational Competition Robot Car — Main Firmware
 * Target Board : ESP32 (NodeMCU-32S / ESP32 DevKit V1)
 * Safety       : Passive soft foam bumper ONLY (no sharp blades or weapons)
 * License      : MIT License (clean-room implementation)
 */

#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include "config.h"
#include "comp_motor.h"
#include "battery_monitor.h"
#include "perf_logger.h"
#include "competition_modes.h"
#include "web_ui.h"

CompMotor          g_motors;
BatteryMonitor     g_battery;
PerfLogger         g_logger;
CompetitionManager g_comp(g_motors, g_battery, g_logger);
WebServer          g_http(HTTP_PORT);
WebSocketsServer   g_ws(WS_PORT);

static uint32_t g_lastTeleMs = 0;

void setup() {
    Serial.begin(SERIAL_BAUD);
    delay(200);
    Serial.println("=== 2WD Competition Robot Car Boot ===");

    pinMode(PIN_STATUS_LED, OUTPUT);
    digitalWrite(PIN_STATUS_LED, LOW);

    g_motors.begin();   // Guaranteed stopped
    g_battery.begin();
    g_comp.begin();

    WiFi.mode(WIFI_AP);
    const bool hasPwd = (WIFI_AP_PASSWORD != nullptr) && (strlen(WIFI_AP_PASSWORD) >= 8);
    WiFi.softAP(WIFI_AP_SSID, hasPwd ? WIFI_AP_PASSWORD : nullptr);

    g_http.on("/", HTTP_GET, []() {
        g_http.send_P(200, "text/html", WEB_UI_HTML);
    });
    g_http.on("/status", HTTP_GET, []() {
        g_http.send(200, "application/json", g_comp.buildTelemetryJson());
    });
    g_http.begin();

    g_ws.begin();
    g_ws.onEvent([](uint8_t num, WStype_t type, uint8_t* payload, size_t len) {
        if (type == WStype_CONNECTED) {
            String t = g_comp.buildTelemetryJson();
            g_ws.sendTXT(num, t);
        } else if (type == WStype_DISCONNECTED) {
            g_comp.handleDisconnect();
        } else if (type == WStype_TEXT && payload && len > 0 && len < 64) {
            char buf[64];
            memcpy(buf, payload, len);
            buf[len] = '\0';
            g_comp.handleCommand(String(buf));
        }
    });

    Serial.print("[WIFI] AP ready at http://");
    Serial.println(WiFi.softAPIP());
}

void loop() {
    g_http.handleClient();
    g_ws.loop();
    g_battery.update();
    g_comp.update();

    if ((millis() - g_lastTeleMs) >= TELEMETRY_MS) {
        g_lastTeleMs = millis();
        if (g_ws.connectedClients() > 0) {
            String t = g_comp.buildTelemetryJson();
            g_ws.broadcastTXT(t);
        }
    }
}
