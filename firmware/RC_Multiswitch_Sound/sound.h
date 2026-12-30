/*
 * sound.h  -  Soundteil des RC-Multiswitch-Sound (ESP32-S3)
 *
 * 1:1 aus ESP32-Sound-Basis_Ziege-One v7.21 uebernommen (ESP32-RC-Sound.ino,
 * config.h/.cpp, WebServerManager.cpp), ohne die Teile, die hier der
 * Schaltteil macht oder die es auf dieser Platine nicht gibt:
 *   - RC-System, MKan-Gruppen, WLAN, Geraetename, UART B/C, OTA und das
 *     Flash-Backup gehoeren dem Schaltteil (RC_Multiswitch_Sound.ino) und
 *     gelten fuer beide Teile gemeinsam.
 *   - Hardware V1/V2 (PWM- und Pin-Eingaenge), PWM-Skalierung, Port C als
 *     SoftwareSerial und der WifiPin (GPIO13) entfallen. Motor und Sounds
 *     schalten nur ueber den Bus (SBUS oder CRSF); seit v1.28 auch ohne
 *     Reste davon in Quellen-Listen und Weboberflaeche (wie Sound Mini).
 * Eigene Einstellungen des Soundteils: Motor, Sound 1-24 (Quelle, Lautstaerke,
 * Modus, Name), Sound-Adresse (CRSF), Einkanal Kanal/Mode (SBUS) und die
 * S.Port Poll-IDs. Gespeichert im NVS-Namensraum "snd".
 */
#pragma once
#include <Arduino.h>
#include <WebServer.h>
#include "src/RC_Common/lua_menu.h"

// v1.18: Anzahl MKan-Gruppen (Schaltteil, gilt auch fuer die Sound-Quelle
// "MKan"): 3 Gruppen = MKan 1-24, Quelle 80-103.
static constexpr int MULTISW_NUM_GROUPS = 3;
static constexpr int MKAN_SRC_FIRST     = 80;
static constexpr int MKAN_SRC_LAST      = MKAN_SRC_FIRST + 8 * MULTISW_NUM_GROUPS - 1;  // 103

// Motor (0) + 24 Zusatzsounds = 25 Slots, wie in der Sound-Basis
static constexpr int SND_NUM_SLOTS = 25;
static constexpr int SND_NAME_LEN  = 17;   // 16 Zeichen + Null

// v1.07: Sound-Zuordnung (sound_map.h). Jede Datei behaelt ihren Namen, pro
// Platz steht in scfg.Sound_File[], welche Datei dort spielt: 0 = Loop,
// 1 = Standgas, 2 = Start, 3.. = Sound 1-24. Leerer Name = Platz leer.
static constexpr int    RCSOUND_NUM_SOUNDS = SND_NUM_SLOTS - 1;
static constexpr int    SND_FILE_SLOTS     = 3 + RCSOUND_NUM_SOUNDS;
static constexpr size_t SND_NAME_MAX_BASE  = 40;   // SD-Karte: Name ohne ".wav"
static constexpr size_t SND_FILE_LEN       = 48;   // >= SND_NAME_MAX_BASE + ".wav" + Null

// v1.10: im Lua-Menue ein Ordner "Sounds" mit Auswahl "Sound Nr" fuer alle
// 24 Sounds, danach die Sound-Zuordnung. Gleich in allen Soundmodulen.
// v1.11: Ordner Sounds = Feld 51 (Felder 52-58), Sound-Zuordnung 59-62.
static constexpr uint8_t SND_LUA_FIRST_ID  = 51;
static constexpr uint8_t SND_LUA_FIELDS    = 8 + 4;   // Sounds-Ordner + Sound-Zuordnung

struct SoundConfig {
    int Source_Start_Sound[SND_NUM_SLOTS];   // Quelle Motor(0) + Sound 1-24
    int Volumen_Sound[SND_NUM_SLOTS];        // Lautstaerke 0-200
    int Mode_Sound[SND_NUM_SLOTS];           // 0=Normal, 1=Loop, 2=Tippbetrieb

    int Source_Speed_Sound_0;    // Quelle Motorgeschwindigkeit
    int throttle_mode;           // 0=Eine Richtung, 1=Zwei Richtungen
    int Min_Speed_Sound_0;       // Mindestgeschwindigkeit Motor (%)
    int Max_Speed_Sound_0;       // Maximalgeschwindigkeit Motor (%)
    int shutdowndelay;           // Motor aus Standgas Verzoegerung (s)
    int engine_on_toggle;        // 0=Normal, 1=Toggle
    int throttle_ramp;           // Gas-Rampe (%/s)
    int throttle_dead_band;      // Standgas-Totband (%)

    int Einkanal_Channel;        // SBUS-Kanal fuer Einkanal-Sounds (999=aus)
    int Einkanal_mode;           // 0=Normal, 10-13=WM-Adresse 0-3
    int modul_adress;            // Sound-Adresse: Einkanal-Sounds (EK) bei CRSF

    uint8_t sport_poll_id[2];    // S.Port Physical Poll-ID Sensor 1+2
    uint8_t sport_src;           // v1.17: Index Zellen-Quelle (0 = Quelle 1+2), NVS "spsrc"

    // NEU (Entwurf 28.10.2026): eigener Name je Sound, Index 0 = Motor
    char Sound_Name[SND_NUM_SLOTS][SND_NAME_LEN];

    // v1.07: Dateiname je Platz (ohne "/"), siehe SND_FILE_SLOTS oben.
    // Werkseinstellung: loop.wav, shut.wav, start.wav, sound1.wav ...
    char Sound_File[SND_FILE_SLOTS][SND_FILE_LEN];
};

extern SoundConfig scfg;

// Speichern: wie in der Sound-Basis 500 ms nach der letzten Aenderung,
// zurueckgehalten solange nach einer SD-Schreibaktion der Cooldown laeuft.
void soundMarkDirty();
// v1.37: true waehrend loop() einen Lua-Schreibbefehl ausfuehrt (sound.cpp)
extern bool soundLuaInWrite;
void soundLoadConfig();
void soundSaveNow();           // sofort (Neustart, /api/save)
void soundQuiet();             // v1.44: vor dem Neustart alle Sounds weich ausblenden
void soundSavePending();       // aus loop()
void soundResetConfig();       // Werkseinstellung des Soundteils
void soundWipeFiles();         // v1.20: alle WAV-Dateien auf der SD loeschen (Werkseinstellung mit Haken)

// Ablauf (siehe setup()/loop() in RC_Multiswitch_Sound.ino)
void soundApplyBoardPins();   // v1.22: I2S-Pins der Platine (Anfang setup())
void soundSetupEarly();        // SD-Karte, Motor-Dateien (vor dem WLAN-Start)
void soundSetupLate();         // SD-Lese-Task, Sample-Puffer (nach dem WLAN-Start)
void soundLoop();

// v1.04 USB-Laufwerk (usb_drive.cpp): Karte an den PC abgeben / zurueckholen
void soundStorageRelease();    // Sounds stoppen, Dateien schliessen, SD sperren
void soundStorageReload();     // SD neu einbinden, Sperre aufheben, Motor-Dateien laden

// v1.19: Sound-Pause waehrend Firmware-Update per WLAN (/api/otaprep)
void soundOtaPause(bool on);
bool soundOtaPaused();

// Einkanal-Sounds (Quelle "EK", 70-77)
void soundOnSwitchBits(uint8_t addr, uint8_t bits);  // CRSF, WM-Protokoll
void soundOnSbus(uint16_t ch);                       // SBUS, Kanal scfg.Einkanal_Channel
uint16_t soundEinkanalData();

bool isValidEinSource(int c);
bool isValidSpdSource(int c);   // v1.28: Quelle Speed nur BUS 0-15 oder 999
bool soundEngineRunning();     // v1.07: Motor laeuft (Leerlauf-Schleife)

// Lua-Menue: Motor (25-37) und Sound 1..count (ab 51), dahinter der Ordner
// "Sound-Zuordnung" (v1.07, 4 Felder direkt nach dem letzten Sound). Die Felder im Ordner
// "Einstellungen" baut der Schaltteil, die Lese-/Schreibfunktionen des
// Soundteils stehen hier.
void soundLuaMotor(LuaMenu& m, uint8_t folderId);
void soundLuaSounds(LuaMenu& m);   // v1.10: Ordner "Sounds" + Sound-Zuordnung ab SND_LUA_FIRST_ID
uint8_t sndLuaGetAddr(uint8_t);
void    sndLuaSetAddr(uint8_t, uint8_t v);
uint8_t sndLuaGetEkChannel(uint8_t);
void    sndLuaSetEkChannel(uint8_t, uint8_t v);
uint8_t sndLuaGetEkMode(uint8_t);
void    sndLuaSetEkMode(uint8_t, uint8_t v);

// Web: Routen des Soundteils am gemeinsamen Webserver (sound_web.cpp)
void soundWebRegister(WebServer& server);
bool soundSdCooldownActive();
