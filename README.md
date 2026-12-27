# RC-Multiswitch-Sound-ESP32-S3

RC-Multiswitch mit 8 Kanaelen plus Soundmodul auf einem ESP32-S3-DevKitC-1.

Frueher `CRSF-Multiswitch-Sound-ESP32-S3`, umbenannt passend zu RC-Multiswitch-ESP32-C3 und -S3.

Kombiniert den RC-Multiswitch mit einem Soundmodul auf einer Platine: 8 Schaltkanaele ueber TBD62083APG (Nachfolger des ULN2803A) und Soundausgabe ueber I2S, Sounds von microSD. Ziel ist ein Modul fuer Modelle, die Licht und Sound zusammen brauchen.

Ausfuehrliche Projektbeschreibung: [docs/Projektbeschreibung.docx](docs/Projektbeschreibung.docx)

## Projektvideo

[![Projektvideo: CRSF-Ökosystem für RC-Modelle (zum Abspielen anklicken)](https://github.com/mnorden81/RC-CRSF-Router-ESP32-S3/raw/main/docs/video/projektvideo-vorschau.jpg)](https://github.com/mnorden81/RC-CRSF-Router-ESP32-S3/blob/main/docs/video/CRSF-Oekosystem_Projektvorstellung.mp4)

Rund zwei Minuten Überblick über das ganze CRSF-Ökosystem: CRSF-Router, Multiswitch, Soundmodule, der ESP-NOW-CRSF-Link mit Funk in den Modulen und die Prüfstände für WebUI und Lua-Menü. Bild anklicken, dann startet das Video auf GitHub. Das Video liegt im Repo [RC-CRSF-Router-ESP32-S3](https://github.com/mnorden81/RC-CRSF-Router-ESP32-S3/tree/main/docs/video), weil es alle Module gemeinsam zeigt.

## Firmware-Video

[![Firmware-Video Teil 3: Multiswitch-Sound (zum Abspielen anklicken)](https://github.com/mnorden81/RC-CRSF-Router-ESP32-S3/raw/main/docs/video/firmware/vorschau-teil3.jpg)](https://github.com/mnorden81/RC-CRSF-Router-ESP32-S3/blob/main/docs/video/firmware/PiperPilot_Firmware_Teil3_Multiswitch-Sound.mp4)

Teil 3 zeigt den Multiswitch-Sound und das RC-Sound-SD mit Sprecher (ca. 2 Minuten): Ausgänge, Sounds von SD-Karte, MKan-Gruppen, Platine und Lua. Alle sechs Teile der Reihe „PiperPilot Firmware im Überblick“ liegen im Repo [RC-CRSF-Router-ESP32-S3](https://github.com/mnorden81/RC-CRSF-Router-ESP32-S3/tree/main/docs/video/firmware).

## Testaufbau

[![Testaufbau: ELRS-Empfänger mit CRSF-Link, dazu vier Module drahtlos per ESP-NOW, alle im ELRS-Lua des Senders sichtbar](https://github.com/mnorden81/ESP32_ESP-NOW_CRSF-Link/raw/main/docs/testaufbau-funk.jpg)](https://github.com/mnorden81/ESP32_ESP-NOW_CRSF-Link#testaufbau)

Das ganze System auf dem Tisch: Am ELRS-Empfänger hängt ein [ESP32_ESP-NOW_CRSF-Link](https://github.com/mnorden81/ESP32_ESP-NOW_CRSF-Link) per Kabel. Zwei Multiswitch, ein Sound Mini und ein Multiswitch-Sound S3 empfangen per ESP-NOW-Funk, und alle fünf Geräte erscheinen im ELRS-Lua des Senders. Getestet am 01.12.2026.

## Funk mit Wilhelm Meiers ESP-NOW-Master (ab v1.34, Pilot)

Statt eines eigenen CRSF-Links kann das Modul direkt am **ESP-NOW-Master im ELRS-Empfänger** von Wilhelm Meier (wimalopaan) hängen. Der Empfänger läuft dann mit Wilhelms ELRS-Fork ([github.com/wimalopaan/ExpressLRS](https://github.com/wimalopaan/ExpressLRS), Zweig `wmextensions`, Build-Schalter `-DWMESPNOW`, Protokoll v5 oder v6) und schickt Kanäle, Lua-Menü und Schaltbefehle per ESP-NOW an bis zu 4 Module (v6: 3). Ab v1.35 versteht das Modul auch Protokoll v6 (Wilhelms Stand ab 25.12.2026) und antwortet in der Version des Masters; ein v6-Master hat 3 Plätze für Empfänger-Slaves (0xD0 bis 0xD2), der vierte ist für Wilhelms PC-Bridge reserviert. Kein Kabel zum Empfänger, kein zusätzlicher Link.

```
Sender (ELRS 4) ~~ ELRS ~~> Empfänger mit WM-Master ~~ ESP-NOW ~~> dieses Modul (Platz 1-4)
```

So einstellen:
1. RC-System „CRSF aus WM-Master (ESP-NOW v5/v6)“ wählen (WebUI Reiter RC-System, oder Lua: Funk → Betrieb „Funk (WM-Master)“). Gilt auch für das RC-Sound-SD.
2. Im WebUI die **ELRS-Bindephrase** eintragen, dieselbe wie bei Sender und Empfänger, und „Übernehmen“ drücken. Das Modul rechnet daraus die Bindungs-UID (wie ELRS) und speichert nur die UID.
3. Neu starten. Den WLAN-Kanal des Masters sucht das Modul selbst (Vorgabe beim Master: Kanal 1). Solange ein Handy oder PC am WLAN des Moduls hängt, wird nicht gesucht.

Der Reiter „Funk“ zeigt Platz (Alias 0xD0 bis 0xD3), Abfragen pro Sekunde, Verlust, RSSI und ob der Master einen ELRS-Link hat. Im Lua steht unter Funk → Verbindung zum Beispiel „Platz 1 K1 ok“. Meldet der Master „ELRS-Link weg“ oder kommt 100 ms nichts, geht das Modul in seinen Failsafe.

Hinweise aus dem Test am 24.12.2026 (HelloRadio HR8E als Master, Multiswitch S3): bei 20 cm Abstand stabil und ohne Verzögerung (RSSI −49 dBm, längste Lücke 24 ms). Bei 1,5 m nur −81 dBm, weil die WLAN-Antenne kleiner Empfänger schwach ist: Modul nah an den Empfänger legen oder die ESP-NOW-Leistung im ELRS-Lua erhöhen. Für das Menü „ESP-NOW“ im ELRS-Lua das `elrs.lua` aus Wilhelms Fork verwenden.

Auch der eigene Funk (Zentrale/Teilnehmer mit CRSF-Link) kann ab v1.35 statt der Fahrzeug-Kennung eine **Bindephrase** nutzen, zum Beispiel dieselbe wie bei ELRS. Dann bei allen Teilen dieselbe Phrase eintragen; „Löschen“ schaltet zurück auf die Kennung.

## Merkmale
- 8 Schaltkanaele ueber TBD62083APG, Kontroll-LED je Kanal
- UART A (Eingang), UART B und UART C als JST PH 4
- Audio: PCM5102A-DAC mit externem TPA3118-Verstaerker (HW-327, mono, aus VLOAD; Quelle mono: Kanal L direkt an den Verstaerker, kein Mono-Mix)
- microSD-Kartenmodul (6-polig) ueber SPI, Versorgung fest 3,3 V vom ESP32-Board (nur reine 3,3-V-Module verwenden)

## Hardware (Schaltplan v0.10, Platine geroutet und aufgebaut)
Board: ESP32-S3-DevKitC-1 N16R8 (oder Clone)

- Lastspannung 3S LiPo, 9-12,6 V (VLOAD) an CN2 (JST PH 2), TVS-Diode P6KE15A als Schutz.
- Treiber TBD62083APG (DMOS, Nachfolger des ULN2803A, gleiche Pinbelegung; ein ULN2803A passt weiterhin in den Sockel), 8 Kanaele, max. 500 mA je Kanal, Summe aller Kanaele ca. 1,5 A. Spannungsabfall am Ausgang nur ca. 0,2-0,4 V statt ca. 1 V beim ULN2803A.
- R9-R16 (THT 1/4 W) zwischen Treiber-Ausgang und Stiftleiste J1: Es ist kein Wert vorgegeben. Der Anwender muss die Widerstaende selbst passend zu Verbraucher und Lastspannung (3S, 9-12,6 V) auslegen, Strom und Verlustleistung beachten.
- R1-R8 und LED1-LED8 (3 mm) als Kontroll-LED je Kanal, vom Steuersignal Sn (3,3 V) gegen GND. Auch hier legt der Anwender die Werte selbst fest. Eine Empfehlung fuer die Kontroll-LEDs steht im Schaltplan.
- Keine Pulldowns und keine Widerstaende in den UART-Leitungen. Der ESP32 wird aus +5 V von CN1 (BEC/Empfaenger) versorgt.

### Belegung
| Funktion | GPIO |
|---|---|
| S0..S7 | IO4, IO5, IO6, IO7, IO15, IO16, IO1, IO2 |
| UART A (CN1, Eingang) | TX IO17, RX IO18 |
| UART B (J5) | TX IO39, RX IO40 |
| UART C (J6) | TX IO41, RX IO42 |
| SD (SPI) | CS IO10, MOSI IO11, SCK IO12, MISO IO13 |
| I2S | BCLK IO14, LRCK IO21, DOUT IO47 |

### Anschluesse
- CN1, J5, J6: UART A/B/C als JST PH 4 horizontal (S4B-PH-K)
- CN2 Last 3S LiPo (9-12,6 V) (JST PH 2), CN4 Lautsprecherausgang (JST PH 2, SPK+ / SPK-)
- J2 PCM5102A-Modul: Pin 1-6 = Stiftleiste (VIN, GND, LCK, DIN, BCK, SCK), Pin 7-10 = Ausgangspads G, R, G, L. Die Quelle ist mono: Pad L (Pin 10) und G (Pin 7, 9) gehen per Leiterbahn direkt an J11, Pad R (Pin 8) bleibt unbenutzt (No-Connect). Kein Mono-Mix, keine Mischwiderstaende.
- J11 TPA3118-Modul (HW-327), wird auf die Platine geloetet: Pad 1 IN, 2 GND, 3 PWR+ (VLOAD), 4 PWR- (GND), 5 OUT+ und 6 OUT- (zu CN4); die MUTE-Pads bleiben offen
- J9 microSD-Modul (6 Pins, VCC an 3V3 des ESP32-Boards, eigener Footprint mit Befestigungsloechern)

**Anleitung S.Port-Kabel (LiPo-Sensor FLVSS):** Pinbild, Kabel mit Diode 1N4148 und 10 kΩ nach GND, Einstellung in Lua und WebUI: [Anleitung öffnen](https://raw.githack.com/mnorden81/RC-Multiswitch-Sound-ESP32-S3/main/docs/sport-kabel.html) (Datei [`docs/sport-kabel.html`](docs/sport-kabel.html)).

### Hinweise
- Gesperrte GPIOs: IO0/3/45/46 (Strapping), IO19/20 (USB), IO26-37 (Flash/PSRAM), IO43/44 (UART0). IO38/48 je nach Board an der RGB-LED.
- Footprint ESP32-S3-DevKitC-1_THT mit Reihenabstand 25,4 mm. Vor dem Layout am echten Board nachmessen. Eigene Footprints fuer PCM5102A, microSD-Modul und TPA3118-Modul liegen in hardware/footprints.pretty; die Masse sind aus Fotos geschaetzt und vor dem Layout nachzumessen.
- Nicht gleichzeitig USB und BEC anschliessen, ohne die Schutzdiode des Boards zu pruefen.

## Bauanleitung

Schritt für Schritt von den einzelnen Bauteilen bis zum getesteten Modul: Stückliste, Bestücken mit Fotos und Bestückungsplan, Anschlüsse, Inbetriebnahme, Gehäuse und Fehlersuche.
[Bauanleitung öffnen](https://raw.githack.com/mnorden81/RC-Multiswitch-Sound-ESP32-S3/main/docs/bauanleitung/Bauanleitung.html) (Datei: [`docs/bauanleitung/Bauanleitung.html`](docs/bauanleitung/Bauanleitung.html)).

## Firmware (v1.24)
Arduino-Sketch [firmware/RC_Multiswitch_Sound](firmware/RC_Multiswitch_Sound), Beschreibung in [firmware/README.md](firmware/README.md), alle Versionen in [CHANGELOG.md](CHANGELOG.md).

Reine Zusammenfuehrung von zwei bestehenden Firmwares:
- Schaltteil: RC-Multiswitch-ESP32-S3 v4.06 (= ESP32-Multiswitch-Basis V3/TXRX mit S3-Teilen): 8 Ausgaenge, Blinken, PWM, MWprop, bis 3 Konfigurationen je Ausgang, MKan-Gruppen, CRSF-Modulkette.
- Soundteil: ESP32-Sound-Basis_Ziege-One v7.21: Motor (start/loop/shut) und 24 Sounds von der SD-Karte, Upload der WAV-Dateien per WLAN.
- Gemeinsam: RC-System (CRSF oder SBUS auf UART A), WLAN und Web-UI, Lua-Menue am Sender, UART B/C (CRSF-Modulkette, S.Port, GPS, Raw), Firmware-Update per WLAN, Einstellungs-Backup im Flash und auf der SD-Karte.

Neu gegenueber den Basis-Firmwares (Entscheidungen 21.-28.10.2026):
- Zwei Adressen: Schalt-Adresse (Ausgaenge, zugleich CRSF-Geraeteadresse) und Sound-Adresse (Einzelkanal-Sounds). Gleiche Zahl = dieselben Schalter schalten beides.
- Status-LED in der Web-UI waehlbar: IO48 (DevKitC-1 v1.0, Vorgabe) oder IO38 (v1.1). Ab v1.08 dasselbe Farbschema wie alle Module: grün langsam = OK, rot schnell = Failsafe / kein RC-Link, rot Aufblitzen (kurz alle 1 s) = kein Signal, blau Doppelblitz = doppelte Moduladresse, violett statt grün/rot = WLAN an. Rot und Grün vertauscht? Lua Global > „LED Farbfolge“ umstellen (Vorgabe GRB).
- Lua-Menue: Ordner zeigen ihren aktuellen Wert (z. B. „Ausgang 1 (Kanal_L 5)“, „Einstellungen (ELRS CRSF)“), Felder ohne Wirkung werden ausgeblendet (z. B. reine SBUS-Felder, Blinkzeiten bei Dauerlicht). Das RC-System wird im Lua nur angezeigt, umstellen geht in der Web-UI. Reihenfolge im Hauptmenü: Version, Global, Ausgang 1–8, WLAN, UART B/C, Motor, Einstellungen, Gerätename, Sounds, Sound-Zuordnung, Funk.
- Klangqualität (ab v1.12): Mischer repariert. Ein Kanal wurde bei jedem negativen Sample zerstört, der eingebaute „Kompressor“ hat alles über ca. −9 dB verzerrt (jetzt ein sauberer Begrenzer, der nur bei Übersteuerung eingreift), Volumen über 100 % kippt nicht mehr über, andere Abtastraten und die Motor-Drehzahl werden weich umgerechnet (lineare Interpolation, kein Phasensprung an der Puffergrenze), 8-Bit-WAV wird richtig gelesen. Auf Hardware getestet (v1.14, 01.12.2026).
- Lua-Ordner „Ausgaenge“ (ab v1.11, wie Multiswitch v5.05): oben „Ausgang Nr“ (1–8) wählen, darunter die Einstellungen dieses Ausgangs. 71 statt 132 Lua-Felder.
- Lua-Ordner „Sounds“ (ab v1.10, gleich in allen Soundmodulen): oben „Sound Nr“ (1–24) wählen, darunter Name, Quelle, Kanal Nr, Volumen, Wiedergabe Mode und Test Sound dieses Sounds. Damit sind alle 24 Sounds am Sender einstellbar.
- Funk (ab v1.10, wie Multiswitch v5.04 und CRSF-Router): RC-System „CRSF + Funk senden (Zentrale)“ am Empfänger oder „CRSF aus Funk (Teilnehmer)“, dann bleibt UART A frei. Kennung und Funkkanal bei allen Modulen eines Fahrzeugs gleich einstellen (Reiter RC-System, Karte „Funk“, oder Lua-Ordner „Funk“). Reiter „Funk“ zeigt Verbindung, Verlust und RSSI. Der Access Point läuft dann auf dem Funkkanal.
- Eigener Name je Sound und je Ausgang (16 Zeichen), Vorgabe "Sound N" bzw. "Ausgang N".
- MKan-Gruppe 3 (ab v1.18): neben Gruppe 1 und 2 eine dritte Gruppe mit eigener CRSF-Gruppenadresse bzw. eigenem SBUS-Kanal, zusammen 24 MKan-Schaltbits (Quelle „MKan3“ bei den Ausgängen, „MKan“ 1–24 bei Sounds und Motor).
- Firmware-Update per WLAN sicherer (ab v1.19): Sounds werden vorher angehalten, die Seite ist während des Uploads gesperrt, die Debug-Seite zeigt den letzten Neustart-Grund (z. B. Brownout).
- Failsafe und Leck-Aktion je Ausgang (ab v1.24, wie RC-Multiswitch v5.12): bei Signalverlust Aus, Halten, An oder Blinken (langsam, schnell, Blitz) mit eigenem PWM-Wert. Mit Leckagesensor an UART B und/oder C (ab v1.42 zwei getrennte Fühler, auch rotes Modul S8050) kann jeder Ausgang bei Leck-Alarm z. B. die Lenzpumpe einschalten oder ein Warnlicht blinken lassen, auch ohne Signal und mit Nachlauf. PWM-Quelle wahlweise Festwert, MWprop (Widget) oder RC-Kanal 1–16 (Poti/Schieber).
- Tipp: Alle Module haben im WLAN dieselbe Adresse 192.168.1.1. Fehlen nach einem Update oder Modulwechsel Einstellungen in der Weboberfläche (z. B. die Leck-Zeilen), hat der Browser noch eine alte Datei zwischengespeichert: Seite mit **Strg+F5** neu laden.
- Werkseinstellung (ab v1.20, gleich in allen Modulen): Web-UI Karte „Werkseinstellungen“, Lua-Ordner „Werkseinstellung“ oder BOOT-Taste 10–15 s halten und loslassen. Löscht alle Einstellungen, LED-Pin, Backups und Sound-Dateien bleiben (Sounds nur mit Haken „Auch alle Sound-Dateien löschen“). Vorher entsteht eine Rückhol-Kopie, „Letzten Reset rückgängig“ holt sie zurück.
- Zweite Platine (ab v1.22): Die Firmware läuft auch auf dem [RC-Sound-SD-ESP32-S3](https://github.com/mnorden81/RC-Sound-SD-ESP32-S3) (ESP32-S3-Zero, nur Sound, ohne Ausgänge). Auswahl „Platine“ im Reiter RC-System oder Lua Global, ohne gespeicherte Wahl erkennt das Modul den S3-Zero am 4-MB-Flash. Pins siehe `BOARDS[]` in [board_config.h](firmware/RC_Multiswitch_Sound/board_config.h).

## Firmware flashen

Es gibt vier Wege. Ein neues Modul wird einmal per USB geflasht (am einfachsten mit Weg 1), danach geht jedes Update bequem per WLAN (Weg 3).

| Weg | Braucht | Einstellungen im Modul |
|---|---|---|
| 1. PiperPilot Web-Flasher | nur Chrome oder Edge | bleiben erhalten (beim Installieren „nicht löschen“ wählen) |
| 2. Arduino IDE | Arduino IDE 2.x | bleiben erhalten |
| 3. Update per WLAN | Handy oder PC mit WLAN | bleiben erhalten |
| 4. Datei aus GitHub Actions + esptool-js | Chrome oder Edge, GitHub-Konto | werden **gelöscht** |

### Weg 1: PiperPilot Web-Flasher (am einfachsten)

1. Modul mit einem USB-**Datenkabel** an den PC stecken (kein reines Ladekabel).
2. In **Chrome** oder **Edge** den [PiperPilot Web-Flasher](https://mnorden81.github.io/PiperPilot-Web-Flasher/) öffnen (Firefox geht nicht).
3. Bei **RC-Multiswitch-Sound** das Board **ESP32-S3** wählen, **Installieren** klicken und den COM-Port des Moduls wählen.
4. Fragt der Flasher, ob das Modul gelöscht werden soll („Erase device“), **nicht löschen** wählen: Einstellungen und Sicherungen im Flash bleiben erhalten. Löschen setzt alles auf Werkseinstellung (bei einem neuen Modul egal).
5. Warten, bis die Installation fertig gemeldet wird. Fertig.

Der Web-Flasher bietet immer das [neueste freigegebene Release](https://github.com/mnorden81/RC-Multiswitch-Sound-ESP32-S3/releases/latest) an. Der Knopf **Vorschau** daneben zeigt Weboberfläche und Lua-Menü dieser Version im Browser. Findet der Flasher das Modul nicht: Modul mit der BOOT-Taste in den Flash-Modus bringen (siehe Weg 2, „Wenn das Hochladen nicht klappt“).

### Weg 2: Arduino IDE

**Einmalig einrichten**

1. Arduino IDE 2.x installieren (https://www.arduino.cc/en/software).
2. **Datei → Einstellungen → Zusätzliche Boardverwalter-URLs**: `https://espressif.github.io/arduino-esp32/package_esp32_index.json` eintragen.
3. **Werkzeuge → Board → Boardverwalter**: „esp32“ suchen, **esp32 von Espressif Systems** in Version **3.0.7 (in GitHub getestet; 3.3.12 geht auch)** installieren.
4. **Werkzeuge → Bibliotheken verwalten**: **Bolder Flight Systems SBUS 8.1.4**, **TinyGPSPlus 1.0.3** suchen und in genau dieser Version installieren.
   Alles andere (z. B. `src/RC_Common/`) liegt schon im Sketch-Ordner.

**Flashen**

1. Repo herunterladen: oben auf GitHub **Code → Download ZIP**, entpacken (oder den vorhandenen Ordner nehmen).
2. In der Arduino IDE **Datei → Öffnen** und `firmware/RC_Multiswitch_Sound/RC_Multiswitch_Sound.ino` wählen.
3. Unter **Werkzeuge** einstellen:

   | Einstellung | Wert |
   |---|---|
   | Board | **ESP32S3 Dev Module** |
   | USB CDC On Boot | **Enabled** |
   | USB Mode | **USB-OTG (TinyUSB)** (ab v1.04, für die SD-Karte als USB-Laufwerk; mit „Hardware CDC and JTAG“ läuft alles außer dem Laufwerk) |
   | Upload Mode | **USB-OTG CDC (TinyUSB)** (beim Hochladen über die Buchse „USB“) |
   | Flash Size | 4MB (32Mb) |
   | Partition Scheme | **Minimal SPIFFS (1.9MB APP with OTA/128KB SPIFFS)** |
   | PSRAM | **Disabled** |
   | Erase All Flash Before Sketch Upload | **Disabled** (sonst sind die Einstellungen weg) |

4. ESP32-S3-DevKitC-1 mit einem USB-**Datenkabel** an der Buchse **USB** an den PC stecken (die Buchse „UART“ geht auch, braucht aber evtl. den Treiber für den USB-Seriell-Chip CP210x oder CH343). Dann unter **Werkzeuge → Port** den neuen COM-Port wählen. Hinweis: Läuft die Firmware ab v1.04 (TinyUSB), bekommt das Modul eine andere COM-Port-Nummer als im Flash-Modus. Nach dem Hochladen also ggf. den Port neu wählen.
5. Auf den Pfeil **Hochladen** klicken. Am Ende steht „Hard resetting via RTS pin…“.
6. Das Modul startet von selbst neu. Wenn nicht: USB-Kabel kurz abziehen und wieder einstecken.

**Wenn das Hochladen nicht klappt** („Failed to connect“ oder „No serial data received“): Taste **BOOT** gedrückt halten, kurz **RST** drücken, BOOT loslassen. Das Board ist jetzt im Flash-Modus. Noch einmal **Hochladen**, danach einmal **RST** drücken.

### Weg 3: Update per WLAN (OTA)

1. Die Datei `RC_Multiswitch_Sound.ino.bin` besorgen: aus dem [neuesten Release](https://github.com/mnorden81/RC-Multiswitch-Sound-ESP32-S3/releases/latest) (Datei `esp32s3-app.bin`), aus Weg 4 (Schritte 1–4) oder in der Arduino IDE mit **Sketch → Kompilierte Binärdatei exportieren** (liegt dann im Sketch-Ordner unter `build/`). Nicht die `.merged.bin` nehmen.
2. WLAN des Moduls einschalten: BOOT-Taste 2–5 s halten und loslassen (oder Lua „WLAN jetzt“ bzw. automatisch ohne RC-Signal). Name **MultiSwitch**, Passwort `123456789` (falls nicht geändert).
3. Mit Handy oder PC in dieses WLAN gehen und im Browser http://192.168.1.1 öffnen.
4. Reiter **WiFi**, Karte **Firmware-Update (OTA)**: die `.bin`-Datei auswählen und hochladen. Das Modul startet danach neu, die Einstellungen bleiben erhalten.

Schlägt das Update fehl, läuft die alte Firmware einfach weiter. Das Modul beim Update am besten über den Empfänger/BEC versorgen, nicht nur über einen schwachen USB-Anschluss.

### Weg 4: Datei aus GitHub Actions (nur falls der Web-Flasher nicht geht)

GitHub baut die Firmware bei jeder Änderung automatisch (Workflow „Firmware bauen“).

1. Auf GitHub angemeldet sein (sonst gibt es keinen Download-Knopf).
2. In diesem Repo oben auf **Actions** klicken, links den Workflow **Firmware bauen** wählen.
3. Den obersten Lauf mit grünem Haken öffnen (Branch `main`).
4. Ganz unten unter **Artifacts** **RC_Multiswitch_Sound-S3** herunterladen und die ZIP-Datei entpacken. Darin liegen u. a. `RC_Multiswitch_Sound.ino.merged.bin` (Komplett-Image für USB) und `RC_Multiswitch_Sound.ino.bin` (nur für Weg 3).
   Steht dort nichts (Artefakte werden nach 90 Tagen gelöscht): rechts oben **Run workflow** → **Run workflow** klicken, nach ca. 3 Minuten ist ein neuer Lauf fertig.
5. ESP32-S3-DevKitC-1 mit einem USB-**Datenkabel** an den PC stecken (Buchse „USB“ oder „UART“, beide gehen). Für die Buchse „UART“ braucht Windows evtl. den Treiber für den USB-Seriell-Chip (CP210x oder CH343).
6. In **Chrome** oder **Edge** die Seite https://espressif.github.io/esptool-js/ öffnen (Espressif-Web-Flasher, Firefox geht nicht).
7. **Connect** klicken und den COM-Port des Moduls wählen. Klappt das nicht: Baudrate oben auf `115200` stellen und das Modul mit der BOOT-Taste in den Flash-Modus bringen (siehe Weg 2, „Wenn das Hochladen nicht klappt“).
8. Unter **Flash Address** `0x0` eintragen, mit **Datei auswählen** die `.merged.bin` wählen, dann **Program** klicken.
9. Wenn unten „Leaving…“ steht, das USB-Kabel kurz abziehen und wieder einstecken. Fertig.

> **Achtung:** Das Komplett-Image überschreibt den ganzen Flash (4 MB). Alle Einstellungen und die Sicherungen im Flash (die Sounds und Sicherungen auf der SD-Karte bleiben) sind danach weg. Vorher in der Weboberfläche die Einstellungen als Datei sichern (Schaltteil: Karte **Konfiguration sichern/wiederherstellen** → „Als Datei exportieren“, Soundteil: Karte **Konfiguration sichern / wiederherstellen** → „Export“ oder „Auf SD sichern“) und hinterher dort wieder importieren. Wer die Einstellungen behalten will, nimmt Weg 1, 2 oder 3.

## Sound-Dateien und Zuordnung (ab v1.07)
Hochgeladene WAV-Dateien behalten ihren Namen. Umlaute werden ersetzt (ä → ae), Leerzeichen werden zu `_`, erlaubt sind A-Z, a-z, 0-9, `_` und `-`, höchstens 40 Zeichen plus `.wav`. Welche Datei auf welchem Platz spielt (Loop, Standgas, Start, Sound 1-24), speichert das Modul selbst. Dieselbe Datei darf auf mehreren Plätzen liegen.

- **Web-UI, Tab "Speicher"**: Speicherbelegung, je Platz eine Auswahlliste mit allen Dateien auf der SD-Karte, Liste der Dateien mit "spielt auf ...", Löschen und Hochladen mehrerer Dateien. Änderungen wirken sofort.
- **Lua, Ordner "Sound-Zuordnung"**: Platz wählen, dann bei "Datei" eine der gespeicherten Dateien (lange Namen gekürzt, höchstens 20 Dateien in der Liste).
- Alte SD-Karten laufen weiter: ohne gespeicherte Zuordnung gelten die festen Namen `loop.wav`, `shut.wav`, `start.wav`, `sound1.wav` ... `sound24.wav`.
- Die Zuordnung steht auch in der exportierten Konfiguration (`sound_files`).

**WAV-Prüfung und Löschschutz (ab v1.16):** Die Weboberfläche prüft beim Hochladen den Dateianfang und lehnt Dateien ab, die das Modul nicht abspielen kann (MP3 mit .wav-Endung, komprimiert, 24/32 Bit, mehr als 2 Kanäle, über 48 kHz, zu groß für den freien Speicher). Eine Datei, die noch auf einem Platz liegt, zeigt im Tab „Speicher“ „Belegt“ statt „Löschen“ und lässt sich nur über „Plätze leeren und löschen“ entfernen. Passende Dateien erzeugt die [Sound-Aufbereitung](#sound-aufbereitung-im-browser).

## Ordner
- `hardware/`: KiCad-Projekt (Schaltplan, PCB, PDF, eigene Footprints, fp-lib-table). Entwurfsnotizen in [hardware/README-hardware.md](hardware/README-hardware.md).
- `firmware/`: Firmware (Arduino-Sketch `RC_Multiswitch_Sound`), Build in GitHub Actions.
- `hardware/gehaeuse/`: 3D-Druck-Gehaeuse (STL, STEP, CadQuery-Quelle), siehe [hardware/gehaeuse/README.md](hardware/gehaeuse/README.md).
  - Zwei Versionen: J1 als stehende Stiftleiste (Kabel nach vorne/oben) oder als gewinkelte Stiftleiste 2x8, deren Stecker vorne durch die Wand kommen. 3D-Vorschau mit bestueckter Platine: `hardware/gehaeuse/Gehaeuse3D_Vorschau.html` und `hardware/gehaeuse/Gehaeuse3D_Vorschau_gewinkelt.html`.
- `docs/`: Projektbeschreibung als DOCX.

## Stand
- Hardware: Schaltplan v0.10, Platine geroutet, ein Modul ist aufgebaut (Foto in der Bauanleitung). DRC vom 09.12.2026 (hardware/DRC.rpt): nur zwei bekannte Ueberschneidungen der Abstandsflaechen (J2 und J9 mit U1), keine offenen Verbindungen. Bestueckungsdruck am 10.12.2026 ueberarbeitet, Gerber vor einer neuen Bestellung neu exportieren.
- Firmware: baut in GitHub Actions. v1.14 am 01.12.2026 auf Hardware getestet (Sound geht), v1.21 am 09.12.2026 auf der fertigen Platine: laeuft stabil, WLAN stabil. v1.22 (zweite Platine RC-Sound-SD) noch nicht auf Hardware getestet. Jede neue Version oben in der CHANGELOG.md wird beim Merge auf main automatisch als Release für den PiperPilot-Web-Flasher freigegeben. Änderungen siehe [CHANGELOG.md](CHANGELOG.md).

## Offene Punkte
- R1-R16 vom Anwender je LED bzw. Verbraucher auslegen (3S, ca. 11-12 V); Helligkeit schwankt mit dem Ladezustand.
- ERC mit Schaltplan v0.10 neu ausfuehren (hardware/ERC.rpt ist noch vom 19.10.2026); Symbolbibliothek "local" einbinden (reduziert die Warnungen).
- TPA3118-Modul (HW-327): Modul-Mindestspannung 8 V beachten (3S-Akku nicht unter ca. 9 V entladen, Abschaltung ueber Fahrregler/Unterspannungswaechter), MUTE-Header offen, Leiterbahnbreite und Stromaufnahme gegen CN2/CN4 (JST PH, ca. 2 A je Kontakt) pruefen.
- microSD-Modul muss ein reines 3,3-V-Modul sein (Standard-Module mit Spannungsregler bekommen sonst zu wenig Spannung); Pinreihenfolge am Modul gegen J9 (VCC, CS, MOSI, SCK, MISO, GND) pruefen.
- Gehaeuse (hardware/gehaeuse/) am echten Aufbau pruefen: Hoehe Elko C1 (22 mm angenommen), ESP 13 mm ueber der Platine, Lage USB-C und microSD-Slot
- Firmware-Update per WLAN (OTA) auf der fertigen Platine testen, v1.22 auf Hardware testen.

## Sound-Aufbereitung (im Browser)

[Sound-Aufbereitung öffnen](https://raw.githack.com/mnorden81/RC-Multiswitch-Sound-ESP32-S3/main/werkzeuge/sound-aufbereitung.html#pcm) – prüft Audiodateien (WAV, MP3, M4A …) und wandelt sie passend für dieses Modul um: Multiswitch-Sound S3 (SD-Karte, PCM5102A). Ohne Installation, auch am Handy; nichts wird hochgeladen, alles läuft im Browser. Die Dateien behalten ihren Namen (Umlaute und Leerzeichen werden wie im Modul ersetzt), die Zuordnung zum Sound-Platz geschieht im Modul im Tab „Speicher“. Oben lässt sich das Modul umstellen. Selbst erzeugte, rechtefreie Testsounds (Hupe, Blinker, Rückfahrwarner, Martinshorn, Motor-Leerlauf als Schleife, Sweep 40 Hz–16 kHz) gibt es per Knopf „Testsounds einfügen“ oder direkt in [`werkzeuge/testsounds/`](werkzeuge/testsounds/). Ganze SD-Karte: Mit „SD-Karte öffnen“ (Chrome oder Edge) prüft die Seite alle Sounds im Hauptordner der Karte auf einmal und schreibt die korrigierten Dateien unter demselben Namen zurück; die Originale landen vorher im Ordner `Original-Sicherung` auf der Karte (das Modul liest nur den Hauptordner). In anderen Browsern gibt es die korrigierten Dateien als ZIP.

## Funkspruch-Studio (eigene Sprüche erzeugen)

[Anleitung Funkspruch-Studio](https://github.com/mnorden81/ESP32-Sound-Basis_Ziege-One/tree/main/werkzeuge/funkspruch-studio) (liegt im Repo ESP32-Sound-Basis_Ziege-One) – eigene Funksprüche und Durchsagen für Schiffsmodelle per Texteingabe erzeugen (lokal mit Piper und FFmpeg, Windows) und als passende WAV-Dateien für dieses Modul oder den EdgeTX-Sender exportieren.

## Prüfstand (WebUI und Lua im Browser)

In [`pruefstand/`](pruefstand/) liegt eine Seite, die die echte Weboberfläche und das Lua-Menü dieser Firmware im Browser zeigt (alle Varianten, Modul simuliert): [Prüfstand öffnen](https://raw.githack.com/mnorden81/RC-Multiswitch-Sound-ESP32-S3/main/pruefstand/pruefstand.html). Sie wird bei jeder Firmware-Änderung neu gebaut, die GitHub-Prüfung „Prüfstand" achtet darauf.
