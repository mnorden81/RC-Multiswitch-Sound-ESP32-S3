/*
 * webui.h  –  WiFi-Weboberfläche für RC-Multiswitch-Sound S3
 * Basis RC-Multiswitch-ESP32-S3 v4.06. Die Seite (webui_page.h) enthaelt
 * Schalt- und Soundteil; die Routen des Soundteils (/api/sconfig,
 * /api/sound, /api/debug, SD-Dateien, ...) haengt soundWebRegister()
 * (sound_web.cpp) an denselben Webserver. Konfig 2/3 je Ausgang und die
 * MKan-Gruppen sind nur hier in der Web-UI einstellbar, nicht im Lua.
 * Versionsgeschichte: siehe CHANGELOG.md.
 */

#pragma once

#include <ctype.h>
#include <stdlib.h>
#include <WiFi.h>
#include <WebServer.h>
#include "src/RC_Common/wifi_ap.h"   // RC_Common 1.10.2: DHCP ohne Router, Seite mit Zeitlimit
#include <esp_system.h>   // v1.19: esp_reset_reason()

// ============================================================
//  Forward-Deklarationen
// ============================================================

extern CRSF          crsf;
extern int           RC_System;
extern int           RC_System_boot;
extern int           CRSF_Channel;
extern int           einkanal_mode;
extern int           modul_adress;
extern int           Ausgang_Kanal[8];
extern int           pwm_wert[8];
extern int           mode[8];
extern int           Ausgang_Kanal2[8];         // NEU V3.10: Konfig 2 pro Ausgang
extern int           pwm_wert2[8];              // NEU V3.10: Konfig 2 pro Ausgang
extern int           mode2[8];                  // NEU V3.10: Konfig 2 pro Ausgang
extern int           Ausgang_Kanal3[8];         // NEU V3.10: Konfig 3 pro Ausgang
extern int           pwm_wert3[8];              // NEU V3.10: Konfig 3 pro Ausgang
extern int           mode3[8];                  // NEU V3.10: Konfig 3 pro Ausgang
extern int           EK_Gruppen_Adresse[MULTISW_NUM_GROUPS];      // MKan (v1.18: 3 Gruppen)
extern int           SBUS_Gruppen_Channel[MULTISW_NUM_GROUPS];    // MKan
extern int           SBUS_Gruppen_Mode[MULTISW_NUM_GROUPS];       // MKan
extern char          Ausgang_Name[8][17];
extern uint16_t      channel_output[16];
extern uint16_t      einkanal_Data;
extern bool          BUS_OK;
extern bool          Ausgang[8];
extern const uint8_t OutPin[8];
extern LeakConfig    g_leak[2];          // v1.23: Leckagesensor, v1.42: [1] = UART C
extern char          g_wifi_ssid[33];
extern char          g_wifi_pass[64];
extern char          g_wifi_ip[16];
extern char          g_device_name[24];   // NEU V1.4
extern const uint16_t Version;            // Firmware-Version (z.B. 140 = v1.4)
extern uint8_t       wm_prop_value[8];   // NEU v0.14
extern void          storageSave();
extern void          nvsSave();
extern void          nvsReset();
extern bool          g_wifi_auto;          // NEU v2.00
extern uint16_t      g_wifi_auto_timeout;  // NEU v2.00
extern bool          g_wifi_always_on;     // NEU v2.02
extern uint8_t       g_board;              // v1.22: gewaehlte Platine (NVS "board")
extern const char*   boardName();          // v1.22: beim Start aktive Platine
extern void          boardSave();

// ============================================================
//  Debug
// ============================================================
#ifdef SERIAL_DEBUG
template<typename... A> void _dbg(A... a){ (Serial.print(a),...); Serial.println(); }
#define DBG(...) _dbg(__VA_ARGS__)
#else
#define DBG(...) do{}while(0)
#endif

// ============================================================
//  Manuelle Overrides (Web → Output)
// ============================================================
bool g_manual_override[8] = {};
bool g_manual_state[8]    = {};

// ============================================================
//  WebServer
// ============================================================
static WebServer webServer(80);

// AP-Steuerung (NEU v2.00) - Definitionen weiter unten bei webui_init(),
// hier vorab deklariert, weil handleStatus() (weiter oben im File) den
// aktuellen AP-Status schon mit ausliefert.
bool webui_isApActive();
void webui_enableAP();
void webui_disableAP();

// ============================================================
//  HTML (PROGMEM) – siehe webui_page.h
// ============================================================
#include "webui_page.h"   // WEBUI_HTML: Schalt- und Soundseite zusammen (v1.00)

// ============================================================
//  JSON-Helfer
// ============================================================
static void sendJson(const String& json) {
    webServer.sendHeader("Cache-Control","no-cache");
    webServer.send(200, "application/json", json);
}
static void sendOk()  { sendJson("{\"ok\":true}"); }
static void send404() { webServer.send(404,"application/json","{\"error\":\"not found\"}"); }

// v4.05: JSON-Helfer aus RC_Common (webJsonEscape/-Int/-Bool/-String)

// ============================================================
//  RC-System-Name
// ============================================================
// v4.05: Rolle und Baudrate eines UARTs fuer den Debug-Tab, GPS mit "Auto"
static String portStateText(const UartPort& p) {
  String t = uartRoleName(p.activeRole);
  if (p.activeRole == UROLE_OFF) return t;
  if (p.activeRole == UROLE_GPS && gpsBaudAuto())
    return t + " Auto " + (gpsBaudLocked() ? String(gpsGetBaud()) : String("(sucht)"));
  return t + " " + String(p.baud);
}

static const char* rcName(int sys) {
    switch(sys) {
        case 0: return "FrSky SBUS";
        case 1: return "FlySky SBUS";
        case 2: return "ELRS SBUS";
        case 4: return "CRSF";
        case 5: return "CRSF + Funk (Zentrale)";   // v1.10
        case 6: return "CRSF aus Funk (Teilnehmer)";
        case 7: return "CRSF aus WM-Master";       // v1.34
        default: return "Unbekannt";
    }
}

// ============================================================
//  API: /api/status
// ============================================================
// v1.19: letzter Neustart-Grund fuer die Debug-Seite
static const char* resetReasonText() {
    switch (esp_reset_reason()) {
        case ESP_RST_POWERON:  return "Einschalten";
        case ESP_RST_SW:       return "Neustart durch Firmware (z. B. nach Update)";
        case ESP_RST_PANIC:    return "Absturz (Fehler in der Firmware)";
        case ESP_RST_INT_WDT:
        case ESP_RST_TASK_WDT:
        case ESP_RST_WDT:      return "Watchdog (Firmware haengte)";
        case ESP_RST_BROWNOUT: return "Spannungseinbruch (Brownout)";
        case ESP_RST_DEEPSLEEP:return "Aufwachen aus Tiefschlaf";
        case ESP_RST_EXT:      return "Reset-Pin";
        case ESP_RST_USB:      return "USB";
        default:               return "unbekannt";
    }
}

static void handleStatus() {
    String j = "{";
    // Firmware-Version dynamisch aus Version-Konstante (z.B. 140 -> "v1.40")
    j += "\"version\":\"v" + String(Version / 100) + "." + String(Version % 100 < 10 ? "0" : "") + String(Version % 100) + " " + String(boardName()) + "\",";   // v1.22: mit Platine
    j += "\"bus_ok\":" + String(BUS_OK ? "true" : "false") + ",";
    j += "\"rc_system\":" + String(RC_System_boot) + ",";
  j += "\"rc_system_name\":\"" + webJsonEscape(rcName(RC_System_boot)) + "\",";
        j += "\"rc_system_boot\":" + String(RC_System_boot) + ",";

    // Einkanal
    char hex[8]; snprintf(hex, sizeof(hex), "%02X", einkanal_Data);
    j += "\"einkanal_data_hex\":\"" + String(hex) + "\",";

    // Ausgänge
    j += "\"outputs\":[";
    for (int i = 0; i < 8; i++) {
        if (i) j += ",";
        j += "{";
        j += "\"name\":\"" + webJsonEscape(Ausgang_Name[i]) + "\",";
        j += "\"on\":"    + String(Ausgang[i] ? "true" : "false") + ",";
        j += "\"override\":" + String(g_manual_override[i] ? "true" : "false") + ",";
        j += "\"kanal\":" + String(Ausgang_Kanal[i]) + ",";
        j += "\"pwm\":"   + String(pwm_wert[i]) + ",";
        char mhex[6]; snprintf(mhex, sizeof(mhex), "0x%04X", mode[i]);
        j += "\"mode_hex\":\"" + String(mhex) + "\",";
        j += "\"mode\":" + String(mode[i]) + ",";
        // NEU V3.10: Konfig 2/3 pro Ausgang (optional, Prioritaet 1>2>3)
        j += "\"kanal2\":" + String(Ausgang_Kanal2[i]) + ",";
        j += "\"pwm2\":"   + String(pwm_wert2[i]) + ",";
        j += "\"mode2\":"  + String(mode2[i]) + ",";
        j += "\"kanal3\":" + String(Ausgang_Kanal3[i]) + ",";
        j += "\"pwm3\":"   + String(pwm_wert3[i]) + ",";
        j += "\"mode3\":"  + String(mode3[i]) + ",";
        // v1.24: Failsafe und Leck-Aktion
        j += "\"fs_mode\":" + String(fs_mode[i]) + ",";
        j += "\"fs_pwm\":"  + String(fs_pwm[i])  + ",";
        j += "\"lk_mode\":" + String(lk_mode[i]) + ",";
        j += "\"lk_pwm\":"  + String(lk_pwm[i]);
        j += "}";
    }
    j += "],";
    // v1.24: Leck-Aktion (Rolle Leck gewaehlt, Nachlauf, gerade aktiv)
    j += "\"leak_role\":" + String(leakRoleSelected() ? "true" : "false") + ",";
    j += "\"leak_run\":"  + String(g_leak_run) + ",";
    j += "\"leak_act\":"  + String(leakActionActive(millis()) ? "true" : "false") + ",";

    // Rohkanäle (erste 8)
    j += "\"channels\":[";
    for (int i = 0; i < 8; i++) { if(i)j+=","; j+=channel_output[i]; }
    j += "],";

    // MWprop-Werte (NEU v0.14)
    j += "\"wm_prop\":[";
    for (int i = 0; i < 8; i++) { if(i)j+=","; j+=wm_prop_value[i]; }
    j += "],";

    // CRSF-Diagnose-Zaehler (NEU v2.00) - bei SBUS bleiben sie auf 0
    j += "\"crsf_diag\":{";
    j += "\"raw_bytes\":"    + String(crsf.getRawBytesRx())  + ",";
    j += "\"valid_frames\":" + String(crsf.getValidFrames()) + ",";
    j += "\"crc_errors\":"   + String(crsf.getCrcErrors())   + ",";
    j += "\"device_pings\":" + String(crsf.getDevicePings()) + ",";
    j += "\"param_reads\":"  + String(crsf.getParamReads())  + ",";
    j += "\"param_writes\":" + String(crsf.getParamWrites()) + ",";
    // v4.01: Router-Zaehler
    j += "\"fwd_down\":"    + String(crsf.getFwdDown())    + ",";
    j += "\"fwd_up\":"      + String(crsf.getFwdUp())      + ",";
    j += "\"fwd_dropped\":" + String(crsf.getFwdDropped()) + ",";
    j += "\"down_crc\":"    + String(crsf.getDownCrcErrors()) + ",";
    j += "\"dup_addr\":"    + String(crsf.isDuplicateAddress() ? "true" : "false");
    j += "},";
    // NEU v4.04: UART B/C (Stand beim Booten) + S.Port/GPS-Daten
    j += "\"ports\":{";
    j += "\"b\":\"" + portStateText(g_ports[0]) + "\",";
    j += "\"c\":\"" + portStateText(g_ports[1]) + "\",";
#if defined(UART_C_SERIAL)
    j += "\"has_c\":true,";
#else
    j += "\"has_c\":false,";
#endif
    j += "\"c_dup\":" + String(g_ports[1].duplicate ? "true" : "false");
    if (sportLipoIsActive()) {
        j += ",\"sport\":[";
        // v1.30: Pack 1/2 immer, Pack 3-6 nur wenn ein weiterer FLVSS erkannt wurde
        for (int i = 0; i < SPORT_NUM_SENSORS; i++) {
            if (i >= 2 && !sportPackPoll(i)) continue;
            if (i) j += ",";
            j += "{\"id\":" + String(sportPollToIndex(sportPackPoll(i)) + 1);
            j += ",\"online\":" + String(lipoSensor[i].online ? "true" : "false");
            j += ",\"cells\":" + String(lipoSensor[i].cellCount);
            j += ",\"total\":" + String(lipoSensor[i].totalVoltage, 2);
            j += ",\"min\":"   + String(lipoSensor[i].minCell, 2) + "}";
        }
        j += "],\"sport_polls\":" + String(sportGetPollsSent());
        j += ",\"sport_bytes\":"  + String(sportGetRawBytesRx());
        j += ",\"sport_frames\":" + String(sportGetValidFrames());
        j += ",\"sport_crc\":"    + String(sportGetCrcErrors());
    }
    if (leakIsActive(0)) j += "," + leakStatusJson(0);   // v1.23: Leckagesensor UART B (RC_Common)
    if (leakIsActive(1)) j += "," + leakStatusJson(1);   // v1.42: Leckagesensor UART C
    if (gpsIsActive()) {
        j += ",\"gps\":{\"fix\":" + String(gpsHasFix() ? "true" : "false");
        j += ",\"sats\":" + String(gpsGetSatellites());
        j += ",\"kmh\":"  + String(gpsGetSpeedKmh(), 1) + "}";
    }
    j += "},";
    j += "\"wifi_ap_active\":" + String(webui_isApActive() ? "true" : "false") + ",";
    j += "\"uptime_s\":" + String(millis() / 1000) + ",";                              // v1.19
    j += "\"reset_reason\":\"" + String(resetReasonText()) + "\",";                   // v1.19
    j += "\"heap_min\":" + String(ESP.getMinFreeHeap()) + ",";                          // v1.19
    j += "\"funk\":" + funk.summaryJson();   // v1.10: Funk (null ohne Funk)

    j += "}";
    sendJson(j);
}

// ============================================================
//  API: /api/config (GET + POST)
// ============================================================
static void handleConfig() {
    if (webServer.method() == HTTP_GET) {
        String j = "{";
        j += "\"rc_system\":"     + String(RC_System)      + ",";
        j += "\"crsf_channel\":"  + String(CRSF_Channel)   + ",";
        j += "\"einkanal_mode\":" + String(einkanal_mode)  + ",";
        j += "\"modul_adress\":"  + String(modul_adress)   + ",";
        j += "\"ek_gadr0\":"    + String(EK_Gruppen_Adresse[0])   + ",";  // NEU V3.00
        j += "\"ek_gadr1\":"    + String(EK_Gruppen_Adresse[1])   + ",";  // NEU V3.00
        j += "\"sbus_gch0\":"   + String(SBUS_Gruppen_Channel[0]) + ",";  // NEU V3.00
        j += "\"sbus_gch1\":"   + String(SBUS_Gruppen_Channel[1]) + ",";  // NEU V3.00
        j += "\"sbus_gmode0\":" + String(SBUS_Gruppen_Mode[0])    + ",";  // NEU V3.00
        j += "\"sbus_gmode1\":" + String(SBUS_Gruppen_Mode[1])    + ",";  // NEU V3.00
        j += "\"ek_gadr2\":"    + String(EK_Gruppen_Adresse[2])   + ",";  // v1.18: Gruppe 3
        j += "\"sbus_gch2\":"   + String(SBUS_Gruppen_Channel[2]) + ",";  // v1.18
        j += "\"sbus_gmode2\":" + String(SBUS_Gruppen_Mode[2])    + ",";  // v1.18
      j += "\"dnam\":\""        + webJsonEscape(g_device_name)  + "\",";
      j += "\"ssid\":\""        + webJsonEscape(g_wifi_ssid)    + "\",";
      j += "\"pass\":\""        + webJsonEscape(g_wifi_pass)    + "\",";
      j += "\"ip\":\""          + webJsonEscape(g_wifi_ip)      + "\",";
        j += "\"wifi_auto\":"      + String(g_wifi_auto ? "true" : "false") + ",";
        j += "\"wifi_auto_timeout\":" + String(g_wifi_auto_timeout) + ",";
        j += "\"wifi_always_on\":" + String(g_wifi_always_on ? "true" : "false") + ",";
        // NEU v4.04: Rollen UART B/C
        j += "\"port_roles\":\"" + String(uartRoleOptions()) + "\",";
        j += "\"portb_role\":" + String(g_port_role[0]) + ",";
        j += "\"portc_role\":" + String(g_port_role[1]) + ",";
        j += "\"portb_baud\":" + String(g_port_baud[0]) + ",";   // v4.05
        j += "\"portc_baud\":" + String(g_port_baud[1]) + ",";
#if defined(UART_C_SERIAL)
        j += "\"has_portc\":true,";
#else
        j += "\"has_portc\":false,";
#endif
        j += "\"portc_dup\":" + String(g_ports[1].duplicate ? "true" : "false") + ",";
        j += leakConfigJson(g_leak[0], 0) + ",";   // v1.23: Leckagesensor UART B (RC_Common)
        j += leakConfigJson(g_leak[1], 1) + ",";   // v1.42: Leckagesensor UART C
        j += "\"leak_run\":" + String(g_leak_run) + ",";   // v1.24: Nachlauf der Leck-Aktion
        // v1.00: Kombimodul (wirkt nach Neustart)
        j += "\"led_pin\":" + String(g_led_pin) + ",";
        // v1.22: Platine (board = gespeicherte Wahl, board_boot = aktiv seit Start)
        j += "\"board\":" + String(g_board) + ",\"board_boot\":" + String(g_board_boot) + ",";
        j += "\"board_names\":\"" + String(BOARD_VARIANT_NAMES[0]) + ";" + String(BOARD_VARIANT_NAMES[1]) + "\",";
        j += "\"has_outputs\":" + String(BOARD_HAS_OUTPUTS ? "true" : "false") + ",";
        j += "\"led_fixed\":" + String(BOARD_LED_FIXED) + ",";
        // v1.10: Funk (wirkt nach Neustart)
        j += "\"funk_id\":" + String(g_funk.id) + ",\"funk_ch\":" + String(g_funk.ch);
        j += ",\"funk_pwr\":" + String(g_funk.pwr) + ",\"funk_rate\":" + String(g_funk.rateMs);
        j += ",\"funk_back\":" + String(g_funk.back ? "true" : "false");
        { char u[18]; funkUidText(g_funk, u, RC_System == 7); j += ",\"funk_uid\":\"" + String(u) + "\""; }   // v1.34
        j += "}";
        sendJson(j);
        return;
    }
    // POST
    if (!webServer.hasArg("plain")) { send404(); return; }
    String body = webServer.arg("plain");
    bool changed = false;

    int v = 0;
    if (webJsonInt(body, "rc_system", v)) {
      v = constrain(v, 0, 7);   // v1.10: 5 = Funk-Zentrale, 6 = Funk-Teilnehmer, v1.34: 7 = WM-Master
      if (v == 3) v = 0;        // v1.36: HoTT entfernt
      if (v != RC_System) { RC_System = v; changed = true; }
    }
    // v1.10: Funk-Einstellungen (wirken nach Neustart)
    {
      FunkConfig fc = g_funk;
      bool fb = fc.back;
      if (webJsonInt(body, "funk_id", v))   fc.id     = (uint8_t)constrain(v, 1, 255);
      if (webJsonInt(body, "funk_ch", v))   fc.ch     = (uint8_t)constrain(v, 1, 13);
      if (webJsonInt(body, "funk_pwr", v))  fc.pwr    = (uint8_t)constrain(v, 2, 20);
      if (webJsonInt(body, "funk_rate", v)) fc.rateMs = (uint8_t)constrain(v, 0, 50);
      if (webJsonBool(body, "funk_back", fb)) fc.back = fb;
      funkConfigClamp(fc);
      String phrase;   // v1.34: Bindephrase -> UID (wie ELRS), die Phrase selbst wird nicht gespeichert
      if (webJsonString(body, "funk_phrase", phrase) && phrase.length()) {
        uint8_t u[6];
        wmUidFromPhrase(phrase.c_str(), u);
        funkSetPhraseUid(fc, RC_System == 7, u);   // RC_Common 1.12.2: WM-Phrase getrennt von der eigenen
      }
      bool clr;   // v1.35: Bindephrase loeschen -> wieder Kennung (Zentrale/Teilnehmer)
      if (webJsonBool(body, "funk_phrase_clear", clr) && clr) funkSetPhraseUid(fc, RC_System == 7, nullptr);
      if (fc.id != g_funk.id || fc.ch != g_funk.ch || fc.pwr != g_funk.pwr ||
          fc.rateMs != g_funk.rateMs || fc.back != g_funk.back ||
          fc.uidSet != g_funk.uidSet || memcmp(fc.uid, g_funk.uid, 6) ||
          fc.ownUidSet != g_funk.ownUidSet || memcmp(fc.ownUid, g_funk.ownUid, 6)) { g_funk = fc; changed = true; }
    }
    if (webJsonInt(body, "crsf_channel", v)) {
      if ((v >= 0 && v <= 15) || v == 999) {
        if (v != CRSF_Channel) { CRSF_Channel = v; changed = true; }
      }
    }
    if (webJsonInt(body, "einkanal_mode", v)) {
      bool valid = (v == 0 || v == 999 || (v >= 10 && v <= 13));
      if (valid && v != einkanal_mode) { einkanal_mode = v; changed = true; }
    }
    if (webJsonInt(body, "modul_adress", v)) {
      v = constrain(v, 0, 20);
      if (v != modul_adress) { modul_adress = v; applyModulAddress(); changed = true; }   // v1.10: sofort
    }
    // NEU V3.00: MKan-Gruppen (CRSF-Adresse bzw. SBUS-Kanal/-Modus je Gruppe)
    if (webJsonInt(body, "ek_gadr0", v)) {
      v = (v == 255) ? 255 : constrain(v, 0, 20);
      if (v != EK_Gruppen_Adresse[0]) { EK_Gruppen_Adresse[0] = v; changed = true; }
    }
    if (webJsonInt(body, "ek_gadr1", v)) {
      v = (v == 255) ? 255 : constrain(v, 0, 20);
      if (v != EK_Gruppen_Adresse[1]) { EK_Gruppen_Adresse[1] = v; changed = true; }
    }
    if (webJsonInt(body, "sbus_gch0", v)) {
      v = (v == 999) ? 999 : constrain(v, 0, 15);
      if (v != SBUS_Gruppen_Channel[0]) { SBUS_Gruppen_Channel[0] = v; changed = true; }
    }
    if (webJsonInt(body, "sbus_gch1", v)) {
      v = (v == 999) ? 999 : constrain(v, 0, 15);
      if (v != SBUS_Gruppen_Channel[1]) { SBUS_Gruppen_Channel[1] = v; changed = true; }
    }
    if (webJsonInt(body, "sbus_gmode0", v)) {
      bool valid = (v == 0 || (v >= 10 && v <= 13));
      if (valid && v != SBUS_Gruppen_Mode[0]) { SBUS_Gruppen_Mode[0] = v; changed = true; }
    }
    if (webJsonInt(body, "sbus_gmode1", v)) {
      bool valid = (v == 0 || (v >= 10 && v <= 13));
      if (valid && v != SBUS_Gruppen_Mode[1]) { SBUS_Gruppen_Mode[1] = v; changed = true; }
    }
    // v1.18: MKan-Gruppe 3
    if (webJsonInt(body, "ek_gadr2", v)) {
      v = (v == 255) ? 255 : constrain(v, 0, 20);
      if (v != EK_Gruppen_Adresse[2]) { EK_Gruppen_Adresse[2] = v; changed = true; }
    }
    if (webJsonInt(body, "sbus_gch2", v)) {
      v = (v == 999) ? 999 : constrain(v, 0, 15);
      if (v != SBUS_Gruppen_Channel[2]) { SBUS_Gruppen_Channel[2] = v; changed = true; }
    }
    if (webJsonInt(body, "sbus_gmode2", v)) {
      bool valid = (v == 0 || (v >= 10 && v <= 13));
      if (valid && v != SBUS_Gruppen_Mode[2]) { SBUS_Gruppen_Mode[2] = v; changed = true; }
    }

    // NEU v2.00: WLAN-Auto-Failsafe
    bool bv = false;
    if (webJsonBool(body, "wifi_auto", bv)) {
      if (bv != g_wifi_auto) { g_wifi_auto = bv; changed = true; }
    }
    if (webJsonInt(body, "wifi_auto_timeout", v)) {
      v = constrain(v, 5, 240);
      if ((uint16_t)v != g_wifi_auto_timeout) { g_wifi_auto_timeout = (uint16_t)v; changed = true; }
    }
    // NEU v2.02: WLAN dauerhaft an
    if (webJsonBool(body, "wifi_always_on", bv)) {
      if (bv != g_wifi_always_on) { g_wifi_always_on = bv; changed = true; }
    }
    // NEU v4.04: Rollen UART B/C, v4.05: Baudrate je UART (wirken nach Neustart)
    const char* roleKey[2] = {"portb_role", "portc_role"};
    const char* baudKey[2] = {"portb_baud", "portc_baud"};
    for (uint8_t i = 0; i < 2; i++) {
      if (webJsonInt(body, roleKey[i], v) && v >= 0 && v < UROLE_COUNT && v != g_port_role[i]) {
        setPortRole(i, (uint8_t)v); changed = true;
      }
      if (webJsonInt(body, baudKey[i], v) && v > 0 && uartBaudValid((uint32_t)v) && (uint32_t)v != g_port_baud[i]) {
        g_port_baud[i] = (uint32_t)v; changed = true;
      }
    }

    // v1.23: Leckagesensor (wirkt sofort), leak_test = 10 s Test-Alarm
    if (leakConfigApply(body, g_leak[0], 0)) changed = true;
    if (leakConfigApply(body, g_leak[1], 1)) changed = true;   // v1.42: UART C (leak2_*)
    // v1.24: Nachlauf der Leck-Aktion in s
    if (webJsonInt(body, "leak_run", v) && v >= 0 && v <= 250 && (uint8_t)v != g_leak_run) {
      g_leak_run = (uint8_t)v; changed = true;
    }

    // v1.00: Status-LED-Pin (wirkt nach Neustart). v1.10: "lua_sounds" entfaellt.
    // v1.22: Platine (wirkt nach Neustart, eigener NVS-Schluessel)
    if (webJsonInt(body, "board", v) && v >= 0 && v < BOARD_VARIANT_COUNT && v != g_board) {
      g_board = (uint8_t)v; boardSave();
    }
    if (webJsonInt(body, "led_pin", v)) {
      int lp = clampLedPin(v);
      if (lp != g_led_pin) { g_led_pin = lp; changed = true; }
    }

    String s;
    if (webJsonString(body, "dnam", s)) {
      s = s.substring(0, sizeof(g_device_name) - 1);
      if (strncmp(g_device_name, s.c_str(), sizeof(g_device_name) - 1) != 0) {
        strncpy(g_device_name, s.c_str(), sizeof(g_device_name) - 1);
        g_device_name[sizeof(g_device_name) - 1] = '\0';
        changed = true;
      }
    }
    if (webJsonString(body, "ssid", s)) {
      s = s.substring(0, sizeof(g_wifi_ssid) - 1);
      if (strncmp(g_wifi_ssid, s.c_str(), sizeof(g_wifi_ssid) - 1) != 0) {
        strncpy(g_wifi_ssid, s.c_str(), sizeof(g_wifi_ssid) - 1);
        g_wifi_ssid[sizeof(g_wifi_ssid) - 1] = '\0';
        changed = true;
      }
    }
    if (webJsonString(body, "pass", s)) {
      s = s.substring(0, sizeof(g_wifi_pass) - 1);
      if (strncmp(g_wifi_pass, s.c_str(), sizeof(g_wifi_pass) - 1) != 0) {
        strncpy(g_wifi_pass, s.c_str(), sizeof(g_wifi_pass) - 1);
        g_wifi_pass[sizeof(g_wifi_pass) - 1] = '\0';
        changed = true;
      }
    }
    if (webJsonString(body, "ip", s)) {
      IPAddress ip;
      if (ip.fromString(s)) {
        s = s.substring(0, sizeof(g_wifi_ip) - 1);
        if (strncmp(g_wifi_ip, s.c_str(), sizeof(g_wifi_ip) - 1) != 0) {
          strncpy(g_wifi_ip, s.c_str(), sizeof(g_wifi_ip) - 1);
          g_wifi_ip[sizeof(g_wifi_ip) - 1] = '\0';
          changed = true;
        }
      }
    }

    if (changed) nvsSave();
    sendOk();
}

// ============================================================
//  API: /api/switch
// ============================================================
static void handleSwitch() {
    if (webServer.method() != HTTP_POST) { send404(); return; }
    if (!webServer.hasArg("plain")) { send404(); return; }
    String body = webServer.arg("plain");

    // ch
    int ch = -1;
    webJsonInt(body, "ch", ch);
    if (ch < 0 || ch > 7) { send404(); return; }

    // release
    bool release = false;
    if (webJsonBool(body, "release", release) && release) {
        g_manual_override[ch] = false;
        sendOk(); return;
    }

    // on/off
    bool on = false;
    if (!webJsonBool(body, "on", on)) { send404(); return; }
    g_manual_override[ch] = true;
    g_manual_state[ch]    = on;
    sendOk();
}

// ============================================================
//  API: /api/output
// ============================================================
static void handleOutput() {
    if (webServer.method() != HTTP_POST) { send404(); return; }
    if (!webServer.hasArg("plain")) { send404(); return; }
    String body = webServer.arg("plain");
    int ch = -1;
    webJsonInt(body, "ch", ch);
    if (ch < 0 || ch > 7) { send404(); return; }
    bool changed = false;
    int val = 0;
    if (webJsonInt(body, "kanal", val)) {
      if (val >= 0 && val <= MKAN_SRC_LAST && val != Ausgang_Kanal[ch]) {  // MKan bis 103 (v1.18)
        Ausgang_Kanal[ch] = val;
        changed = true;
      }
    }
    int pwm_old = pwm_wert[ch];
    if (webJsonInt(body, "pwm", val)) {
      bool validPwm = (val >= 0 && val <= 255) || (val >= 300 && val <= 315) || (val >= 400 && val <= 407);   // v1.45: MWprop 400-407
      if (validPwm && val != pwm_wert[ch]) {
        pwm_wert[ch] = val;
        changed = true;
      }
    }
    // MWprop aktiviert -> Ausgang automatisch einschalten
    if (isMwProp(pwm_wert[ch]) && !isMwProp(pwm_old)) {
        einkanal_Data |= (1 << ch);
    }
    if (webJsonInt(body, "mode", val)) {
      val = constrain(val, 0, 0xFFFF);
      if (val != mode[ch]) {
        mode[ch] = val;
        changed = true;
      }
    }

    // NEU V3.10: Konfig 2 pro Ausgang (optional - 255 = "nicht verwendet")
    if (webJsonInt(body, "kanal2", val)) {
      if ((val == 255 || (val >= 0 && val <= MKAN_SRC_LAST)) && val != Ausgang_Kanal2[ch]) {
        Ausgang_Kanal2[ch] = val;
        changed = true;
      }
    }
    if (webJsonInt(body, "pwm2", val)) {
      bool validPwm = (val >= 0 && val <= 255) || (val >= 300 && val <= 315) || (val >= 400 && val <= 407);   // v1.45: MWprop 400-407
      if (validPwm && val != pwm_wert2[ch]) {
        pwm_wert2[ch] = val;
        changed = true;
      }
    }
    if (webJsonInt(body, "mode2", val)) {
      val = constrain(val, 0, 0xFFFF);
      if (val != mode2[ch]) {
        mode2[ch] = val;
        changed = true;
      }
    }

    // NEU V3.10: Konfig 3 pro Ausgang (optional - 255 = "nicht verwendet")
    if (webJsonInt(body, "kanal3", val)) {
      if ((val == 255 || (val >= 0 && val <= MKAN_SRC_LAST)) && val != Ausgang_Kanal3[ch]) {
        Ausgang_Kanal3[ch] = val;
        changed = true;
      }
    }
    if (webJsonInt(body, "pwm3", val)) {
      bool validPwm = (val >= 0 && val <= 255) || (val >= 300 && val <= 315) || (val >= 400 && val <= 407);   // v1.45: MWprop 400-407
      if (validPwm && val != pwm_wert3[ch]) {
        pwm_wert3[ch] = val;
        changed = true;
      }
    }
    if (webJsonInt(body, "mode3", val)) {
      val = constrain(val, 0, 0xFFFF);
      if (val != mode3[ch]) {
        mode3[ch] = val;
        changed = true;
      }
    }

    // v1.24: Failsafe und Leck-Aktion
    if (webJsonInt(body, "fs_mode", val) && val >= 0 && val < FS_MODE_COUNT && val != fs_mode[ch]) {
      fs_mode[ch] = (uint8_t)val; changed = true;
    }
    if (webJsonInt(body, "fs_pwm", val) && val >= 0 && val <= 255 && val != fs_pwm[ch]) {
      fs_pwm[ch] = (uint8_t)val; changed = true;
    }
    if (webJsonInt(body, "lk_mode", val) && val >= 0 && val < LK_MODE_COUNT && val != lk_mode[ch]) {
      lk_mode[ch] = (uint8_t)val; changed = true;
    }
    if (webJsonInt(body, "lk_pwm", val) && val >= 0 && val <= 255 && val != lk_pwm[ch]) {
      lk_pwm[ch] = (uint8_t)val; changed = true;
    }

    String nm;
    if (webJsonString(body, "name", nm)) {
      nm = nm.substring(0, 16);
      if (strncmp(Ausgang_Name[ch], nm.c_str(), 16) != 0) {
        strncpy(Ausgang_Name[ch], nm.c_str(), 16);
        Ausgang_Name[ch][16] = '\0';
        changed = true;
      }
    }
    if (changed) nvsSave();
    sendOk();
}

// ============================================================
//  API: /api/restart
// ============================================================
// v1.44: RC_Common rc_restart.h - Antwort geht hinaus, 500 ms spaeter
// speichert rcRestartLoop(), blendet die Sounds aus und startet neu (WLAN-AP
// bleibt an, wenn er an war)
static void handleRestart() {
    sendOk();
    rcRestartRequest();
}

// ============================================================
//  API: /api/save  (NEU v2.00)
// ============================================================
// Schreibt die Konfiguration sofort auf Flash, OHNE neu zu starten - anders
// als /api/restart. Wird vom Config-Import gebraucht, der mehrere /api/
// config- und /api/output-Aufrufe hintereinander macht und erst am Ende
// einmal sichern will (statt bei jedem einzelnen Schritt neu zu starten).
static void handleSave() {
    storageSave();
    sendOk();
}

// ============================================================
//  API: /api/wifi  (NEU v2.00)
// ============================================================
// Manueller WLAN-Schalter: wirkt SOFORT ueber webui_enableAP()/
// webui_disableAP(), absichtlich OHNE nvsSave() - wie der bisherige "Test"-
// Schalter fuer Ausgaenge ist das nur ein Laufzeit-Zustand, kein Teil der
// gespeicherten Konfiguration. Fuer dauerhaftes Verhalten siehe wifi_auto/
// wifi_auto_timeout in /api/config.
// v1.19: vor dem Firmware-Update per WLAN Sound anhalten ({"on":true}),
// nach einem Fehlschlag wieder freigeben ({"on":false}).
static void handleOtaPrep() {
    if (webServer.method() != HTTP_POST || !webServer.hasArg("plain")) { send404(); return; }
    bool on = false;
    if (!webJsonBool(webServer.arg("plain"), "on", on)) { send404(); return; }
    soundOtaPause(on);
    Serial.printf("[OTA] Sound-Pause %s\n", on ? "an" : "aus");
    sendOk();
}

static void handleWifi() {
    if (webServer.method() != HTTP_POST) { send404(); return; }
    if (!webServer.hasArg("plain")) { send404(); return; }
    String body = webServer.arg("plain");
    bool enable = false;
    if (!webJsonBool(body, "enable", enable)) { send404(); return; }
    if (enable) webui_enableAP(); else webui_disableAP();
    sendOk();
}

// ============================================================
//  webui_init / webui_handle
// ============================================================
// AP-Start/-Stop als eigene Funktionen (NEU v2.00, uebernommen aus dem
// Soundmodul-Projekt) - vorher direkt in webui_init() und damit nur beim
// Booten (GPIO13 == LOW) moeglich. Jetzt auch zur Laufzeit aufrufbar: manuell
// per /api/wifi oder automatisch per wifiFailsafeCheck() in der .ino.
static bool g_apActive = false;

bool webui_isApActive() { return g_apActive; }

void webui_enableAP() {
    if (g_apActive) return;
    IPAddress apIP, gw, subnet(255,255,255,0);
    if (!apIP.fromString(g_wifi_ip)) apIP.fromString("192.168.1.1");
    gw = apIP;
    WiFi.softAPConfig(apIP, gw, subnet);
    // v1.10: mit Funk auf dessen Kanal (ein Funkteil fuer beides)
    WiFi.softAP(g_wifi_ssid, g_wifi_pass, funk.active() ? funk.channel() : 1);
    funk.wifiChanged();
    rcApDhcpOhneRouter();   // RC_Common 1.10.2: Windows trennt sonst nach einigen Minuten
    g_apActive = true;
    Serial.printf("AP gestartet (Heap frei: %u Bytes), IP: %s\n",
                  (unsigned)ESP.getFreeHeap(), WiFi.softAPIP().toString().c_str());
}

void webui_disableAP() {
    if (!g_apActive) return;
    WiFi.softAPdisconnect(true);   // mit Funk bleibt die STA-Seite (ESP-NOW) an
    funk.wifiChanged();
    g_apActive = false;
    Serial.println("AP gestoppt.");
}

void webui_init() {
    // FIX v2.00: WiFi-Treiber (LWIP/Netif) MUSS initialisiert sein, bevor
    // webServer.begin() unten laeuft - sonst existieren dessen interne
    // FreeRTOS-Queues noch nicht und es kommt beim Anlegen des Server-Sockets
    // zum Absturz ("assert failed: xQueueSemaphoreTake").
    // v1.41: Treiber nur noch im STA-Modus starten (ohne Anmelden, sendet
    // nichts). Vorher WiFi.mode(WIFI_AP): das startete den Access Point mit dem
    // im ESP32 gespeicherten Zugang sofort sichtbar, auch bei "Dauerhaft an"
    // = aus. Den AP schaltet jetzt wirklich nur webui_enableAP() ein
    // (softAP() fuegt AP zu STA hinzu, softAPdisconnect(true) nimmt ihn wieder
    // weg). Mit Funk laeuft STA ohnehin schon (ESP-NOW, funk.begin()).
    WiFi.setSleep(false);
    WiFi.mode(WIFI_STA);

    // NEU v2.02: WLAN dauerhaft an (g_wifi_always_on) uebersteuert den
    // GPIO13-Bootpin vollstaendig - siehe Kommentar bei g_wifi_always_on
    // in der .ino. Default AN, siehe Migrations-Default in nvsLoad().
    // v4.00: WifiPin (GPIO13) entfaellt auf den C3/S3-Platinen.
    // v4.01: Umschalten zur Laufzeit per BOOT-Taster (bootButtonCheck() in der .ino).
    // v1.44: nach einem gewollten Neustart mit eingeschaltetem AP (Web, Lua,
    // Update) sofort wieder an (RC_Common rc_restart.h)
    if (g_wifi_always_on || rcRestartKeepAp()) {
        webui_enableAP();
    }
    webServer.on("/",            HTTP_GET,  []{ rcSendPage(webServer,"text/html",(const uint8_t*)WEBUI_HTML,strlen(WEBUI_HTML)); });   // RC_Common 1.10.2: 3 s Zeitlimit
    webServer.on("/api/status",  HTTP_GET,  handleStatus);
    webServer.on("/api/config",  HTTP_GET,  handleConfig);
    webServer.on("/api/config",  HTTP_POST, handleConfig);
    webServer.on("/api/switch",  HTTP_POST, handleSwitch);
    webServer.on("/api/output",  HTTP_POST, handleOutput);
    webServer.on("/api/restart", HTTP_POST, handleRestart);
    webServer.on("/api/save",    HTTP_POST, handleSave);
    webServer.on("/api/wifi",    HTTP_POST, handleWifi);
    webServer.on("/api/otaprep", HTTP_POST, handleOtaPrep);   // v1.19
    // v4.05: /api/otaupdate, /rc_common.js, /api/uartroles aus RC_Common
    webCommonRegister(webServer, storageSave);
    // v4.06: Einstellungs-Backups im Flash (/api/backup/*, RC_Common)
    cfgBackupRegister(webServer);
    // v1.10: /api/funk, /api/funk/reset (RC_Common funk_link)
    funk.registerWeb(webServer);
    // v1.20: /api/factory, /api/factory/reset, /api/factory/undo (RC_Common)
    rcFactoryRegister(webServer);
    // v1.00: Routen des Soundteils (sound_web.cpp)
    soundWebRegister(webServer);
    // WebServer.begin() bewusst unabhaengig vom AP-Status: der Server lauscht
    // so schon, sobald der AP spaeter per Auto-Failsafe/manuell aktiviert wird
    // (kein erneutes .begin() noetig).
    webServer.begin();
    Serial.println("WebServer gestartet.");
}

void webui_handle() {
    webServer.handleClient();
}
