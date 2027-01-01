# Versionsgeschichte RC-Multiswitch-Sound-ESP32-S3

Die Version wird bei jeder Änderung erhöht, weil sie als CRSF „Parameter Version Number“ an den Sender geht. Neueste Version oben. v1.14 ist auf der Platine getestet (01.12.2026). Seit v1.17 entsteht das Release für den Web-Flasher automatisch, sobald eine neue Version oben in dieser Datei auf main landet (wie bei den anderen Modulen).

## v1.48 (RC_Common 1.15.2)
- **Fix: Im Lua stand unter „Ausgang-Quelle“ Kanal_L/Kanal_H oft weiter „Bit Nr“ statt „RC-Kanal Nr“ (und umgekehrt).** Die Funktion war richtig, nur die Beschriftung nicht: Die Firmware hat das Feld je nach Quelle umbenannt, das ELRS-Lua am Sender liest Feldnamen aber nur beim ersten Laden. Jetzt sind es zwei Felder, „Bit Nr“ (1–8, bei Einzelkanal, MKan1–3) und „RC-Kanal Nr“ (1–16, bei Kanal_L, Kanal_H). Es ist immer nur das passende zu sehen, auch direkt nach dem Umstellen der Quelle. Gleiche Änderung wie RC-Multiswitch v5.31.
- „Test“ steht dafür jetzt am Ende des Ordners „Ausgänge“. Die übrigen Lua-Feldnummern bleiben, Einstellungen bleiben erhalten.
- Noch nicht auf Hardware getestet.

## v1.47 (RC_Common 1.15.2)
- **Fix: Lua-Menü über Funk lief mit der vorigen Version langsam (RC_Common 1.15.2).** Die neue Sendebremse ließ bei Stau auch Pakete mit Lua-Anfragen aus, der Sender musste dann nachfragen. Pakete mit Lua, Kommandos oder Telemetrie haben jetzt Vorrang (bis 16 statt 6 offene Pakete), nur reine Kanal-Frames werden bei Stau ausgelassen.
- **Funk sendet jetzt mit 6 Mbit/s statt 1 Mbit/s** (wie schon der WM-Modus). Eine Zentrale schickt jedes Paket einzeln an jeden Teilnehmer, bei 4 Teilnehmern 400 Pakete pro Sekunde. Mit 1 Mbit/s war die Luft so voll, dass am D1 Mini rund 40 % davon ausfielen (Verlust-Anzeige beim Teilnehmer). Alle Teile empfangen jede Rate, ältere Firmware bleibt kompatibel. Die Reichweite ist etwas geringer, im Modell spielt das keine Rolle.
- Noch nicht auf Hardware getestet.

## v1.46 (RC_Common 1.15.1)
- **Fix: Funk (ESP-NOW) brach nach 1–2 Minuten dauerhaft ab, alle Sensoren gingen verloren (RC_Common 1.15.1).** Aufgefallen am RC-Modellbauer-Soundmodul (D1 Mini) als Zentrale: Nach einem kurzen Stau im Funkteil startete die Selbstheilung ESP-NOW neu, danach war die Warteschlange sofort wieder voll, und das Modul startete den Funk bis zu 8-mal pro Sekunde neu. Es kam nichts mehr durch, die Teilnehmer gingen in den Failsafe und die WebUI war kaum noch erreichbar.
- Jetzt sind höchstens 6 Pakete gleichzeitig unterwegs. Ist das Funkteil voll, wird ein Paket ausgelassen (das nächste Kanal-Frame kommt wenige ms später), das gilt nicht mehr als Fehler. Neu gestartet wird nur noch, wenn 2 s lang gar keine Quittung kommt oder 50 echte Sendefehler hintereinander auftreten, und höchstens einmal je 10 s.
- Das serielle Protokoll nennt beim ersten Sendefehler und bei jedem Neustart den genauen Fehler, offene Pakete und freien Speicher; `/api/funk` hat dazu `lasterr` und `txbusy`.
- Gleicher Funk-Code in allen Modulen mit Funk, deshalb überall mit dieser Version.
- Noch nicht auf Hardware getestet.

## v1.45 (RC_Common 1.15.0)
- **Fix: PWM-Festwert 200–207 ließ sich nicht einstellen** (wie Multiswitch v5.28). Die Firmware merkte sich „MWprop“ als PWM-Wert 200–207. Ein Festwert in diesem Bereich (im Lua oder mit dem Schieber der Weboberfläche, der in 5er-Schritten auf 200 und 205 landet) schaltete den Ausgang deshalb unbemerkt auf MWprop um: Das Lua-Feld „PWM Festwert“ verschwand, der Ausgang blieb dauernd an und folgte MWprop. MWprop liegt jetzt auf 400–407, alle Festwerte 0–255 sind frei.
- Gespeicherte Einstellungen werden beim ersten Start einmal umgerechnet (MWprop bleibt MWprop). Konfigurationsdateien und Flash-Sicherungen älterer Versionen werden beim Import ebenso umgerechnet.
- Noch nicht auf Hardware getestet.

## v1.44 (RC_Common 1.15.0)
- **Neustart einheitlich (RC_Common 1.15.0).** Neue Taste „Modul neu starten“ im Reiter WLAN und neues Lua-Feld „Neustart“ (Nein/Jetzt, ID 101, wie beim CRSF-Router). Web, Lua, Firmware-Update und Werkseinstellung starten jetzt gleich neu: erst offene Einstellungen (Schalt- und Soundteil) speichern, laufende Sounds weich ausblenden (kein Knacken), dann 0,5 s nach der Antwort neu starten. Bei „Platine“ gibt es jetzt auch den Link „Jetzt neu starten“.
- **WLAN bleibt nach einem Neustart an.** War das WLAN vor dem Neustart an (auch nur per BOOT-Taste, Lua oder Auto-WLAN), ist es danach sofort wieder an. Vorher war es nach „Jetzt neu starten“ oder einem Update aus, solange ein RC-Signal anlag, und die Seite fand das Modul nicht mehr. Nach Strom aus gilt wie bisher „Dauerhaft an“.
- Die Seite wartet nach einem Neustart oder Update, bis das Modul wieder antwortet, und lädt dann neu (vorher fest 5 bzw. 15 s).
- **WLAN-Werkseinstellung wie bei allen Modulen:** „Dauerhaft an“ ein, Auto-WLAN ohne RC-Signal aus (bisher ein). Gilt für neue Module und nach einer Werkseinstellung, gespeicherte Einstellungen bleiben.
- Gilt auch für das RC-Sound-SD (gleiche Firmware).
- Noch nicht auf Hardware getestet.

## v1.43 (RC_Common 1.14.1)
- **Schwelle bei „Modul S8050“ ausgeblendet (RC_Common 1.14.1).** Beim roten Modul wirkt die Schwelle nicht (nass ab 0,1 V fest). Die Zeile „Schwelle“ ist dann in der Weboberfläche und im Lua-Menü ausgeblendet, bei den anderen Versorgungen bleibt sie wie bisher.
- Noch nicht auf Hardware getestet.

## v1.42 (RC_Common 1.14.0)
- **Zwei Leckagesensoren getrennt.** Die Rolle Leck geht jetzt an UART B und UART C gleichzeitig. Jeder Fühler hat eigene Einstellungen (Versorgung, Alarm nach, Schwelle, Telemetrie-ID) und meldet einen eigenen Alarm. Vorgabe Telemetrie-ID: UART B 5, UART C 6. Lua: UART B wie bisher Felder 83-88 („Leck B …“), UART C neu 95-100 („Leck C …“). WebUI: Blöcke „Leck UART B“ und „Leck UART C“, Diagnose zeigt beide.
- Die Leck-Aktion der Ausgänge wirkt, sobald einer der beiden Fühler Alarm meldet.
- Update von einer Version mit einem Fühler: Die bisherigen Einstellungen bleiben bei dem UART, der Leck hatte. Der andere bekommt eine Kopie mit der nächsten Telemetrie-ID.
- **Neue Versorgung „Modul S8050“** für das rote Wassersensor-Modul (Anschlüsse S/+/−): S an RX, + an TX, − an GND. Trocken liegt S bei 0 V, nass ab 0,1 V meldet der Fühler Leck. Die Schwelle gilt in dieser Betriebsart nicht.
- Noch nicht auf Hardware getestet.

## v1.41 (RC_Common 1.12.2)
- **WLAN war nach dem Start immer sichtbar, auch bei „Dauerhaft an“ = aus.** Beim Start bereitete die Firmware das WLAN im AP-Betrieb vor (seit v2.00, damit der Webserver nicht abstürzt). Dabei startete der ESP32 aber sofort den zuletzt gespeicherten Zugang, obwohl das Modul sein WLAN für aus hielt. Deshalb schaltete es auch nichts wieder ab. Jetzt wird das WLAN beim Start nur im Empfangsbetrieb (STA, sendet nichts) vorbereitet. Der Zugang erscheint erst, wenn das WLAN wirklich eingeschaltet wird („Dauerhaft an“, Lua, BOOT-Taste, Auto-WLAN bei Signalverlust). ESP-NOW und Lua laufen unverändert.
- Nebenwirkung des Fehlers behoben: Beim WM-Master suchte das Modul den Kanal des Masters nie, weil es das WLAN für eingeschaltet hielt. Jetzt sucht es bei ausgeschaltetem WLAN wie in v1.40 beschrieben.
- Noch nicht auf Hardware getestet.

## v1.40 (RC_Common 1.12.2)
- **Funk ließ sich nach dem WM-Master nicht mehr sauber zurückstellen.** Die Bindephrase für den WM-Master galt nach dem Zurückstellen auch im eigenen Funk (Zentrale/Teilnehmer). Dann zählte statt der Kennung die UID aus der Phrase, und das Modul fand Zentrale oder CRSF-Link ohne Phrase nicht mehr. Jetzt sind beide Phrasen getrennt: Die Phrase im Modus WM-Master gilt nur dort, die optionale Phrase für Zentrale/Teilnehmer wird extra gespeichert. Das Feld „ELRS-Bindephrase“ und „Bindungs-UID“ im WebUI zeigen jeweils die Phrase der gewählten Betriebsart. Eine bisher gespeicherte Phrase bleibt die WM-Phrase; wer im eigenen Funk eine Phrase nutzte, trägt sie dort neu ein.
- **WM-Master: WLAN sprang mit der Kanalsuche mit.** Solange das Modul den WM-Master suchte, wechselte es alle 0,25 s den Funkkanal, und der WLAN-Zugang sprang mit (Handy/Laptop verloren die Verbindung, Einstellungen kamen nicht an). Jetzt sucht es nur bei ausgeschaltetem WLAN. Ist das WLAN an, bleibt es auf dem Startkanal, der dann zum Master passen muss (Vorgabe Kanal 1).
- **WM-Master ohne Bindephrase startet keinen Funk mehr.** Vorher liefen WLAN-Client und ESP-NOW trotzdem an (rund 47 KB Speicher) und CRSF über das Kabel war gesperrt. Jetzt nimmt das Modul CRSF über das Kabel, Lua und WebUI bleiben erreichbar (wie Sound-Basis v7.52).
- Noch nicht auf Hardware getestet.

## v1.39 (RC_Common 1.12.0)
- **SD-Karte fiel sporadisch aus („FEHLER: SD!“, Sounds fehlen nach dem Einschalten).** Wie bei der Sound-Basis v7.52: Manche Karten melden direkt nach dem Einschalten „f_mount failed (3)“, und es gab nur einen Versuch. Außerdem startete der Funk (20 dBm) vor dem Einbinden der Karte. Jetzt werden SD-Karte, Motor-Dateien und Sound-Puffer ganz am Anfang eingebunden, vor Funk und WLAN, mit bis zu 3 Versuchen. Gilt auch für RC-Sound-SD.
- **Puffer-Vorrat für Sounds:** Die Sounds 1–24 teilen sich einen Block für 8 gleichzeitig spielende Sounds (16 KB) statt je zwei eigener Puffer (48 KB, über den Speicher verstreut). Das gibt rund 32 KB mehr freien Speicher und größere zusammenhängende Blöcke für WLAN und Webseite. Spielen schon 8 Sounds, wird ein neunter ausgelassen; die Motorsounds haben weiter eigene Puffer.
- Noch nicht auf Hardware getestet.

## v1.37 (RC_Common 1.12.0)
- **Lua „Sound-Zuordnung“: Dateiliste wird gemerkt.** Bisher las das Modul für jedes Stück der Auswahlliste „Datei“ und beim Auswählen das Verzeichnis neu. Scheiterte eines dieser Lesevorgänge (wenig Speicher bei WLAN, SD kurz belegt), war die Liste leer: am Sender erschien eine gemischte Liste, die Auswahl wurde ignoriert oder landete auf einer anderen Datei. Betrifft auch RC-Sound-SD (gleiche Firmware). Jetzt wird die Liste nur beim Öffnen des Menüs und beim Wechsel von „Platz“ gelesen, ein gescheitertes Lesen ersetzt die gemerkte Liste nie, und Anzeige und Schreiben rechnen mit derselben Liste. Weniger Speicherzugriffe, solange das Lua offen ist.
- Noch nicht auf Hardware getestet.

## v1.36 (RC_Common 1.12.0)
- **RC-System „HoTT (SBUS)“ entfernt.** Bei HoTT fehlte die Umrechnung des Kanalwerts im Einkanal-Betrieb (Schaltteil Modus „Normal“, Soundteil Modi 1 bis 9), Ausgänge und Sounds schalteten dadurch falsch. Da niemand HoTT nutzt und der genaue HoTT-Wertebereich nicht bekannt ist, fällt die Auswahl weg. FrSky, FlySky und ELRS (SBUS) sowie CRSF bleiben.
- War HoTT gespeichert, startet das Modul mit FrSky (SBUS). Die Nummern der anderen RC-Systeme bleiben gleich.
- Noch nicht auf Hardware getestet.

## v1.35 (RC_Common 1.12.0)
- **Eigener Funk optional mit Bindephrase (RC_Common 1.12.0):** Bei Zentrale und Teilnehmer kann jetzt statt der Fahrzeug-Kennung eine Bindephrase gelten (WebUI Funk, Feld „ELRS-Bindephrase“, „Löschen“ = wieder Kennung). Das Modul rechnet daraus die 6-Byte-UID (MD5 wie ELRS, dieselbe wie für den WM-Master) und sendet Paketkopf Version 2; es spricht dann nur mit Teilen mit derselben Phrase. Ohne Phrase bleibt alles wie bisher. Alle Teile eines Fahrzeugs gleich einstellen, auch den CRSF-Link (ab v0.6.0). Im Lua heißt die Kennung dann „Kennung (Phrase gilt)“. Host-Test `test_hdr_v2`.
- **WM-Master: auch Protokoll v6 (RC_Common 1.11.1):** Wilhelm Meier hat seinen ESP-NOW-Master am 25.12.2026 auf Protokoll v6 umgestellt (nicht kompatibel mit v5). Das Modul versteht jetzt v5 und v6 und antwortet in der Version des Masters, alte HR8E-Builds (v5) laufen weiter. Bei v6 hat der Master 3 Plätze für Module (0xD0 bis 0xD2), Platz 4 ist für seine PC-Bridge reserviert; Suchen „nur Steuer-Slaves“ und Abfragen an diesen Platz ignoriert das Modul. Host-Test `test_v6`, noch nicht mit einem v6-Master auf Hardware getestet.

## v1.34 (RC_Common 1.11.0)
- **Neu: Teilnehmer am ESP-NOW-Master von Wilhelm Meier (RC_Common 1.11.0, gleicher Stand wie RC-Multiswitch v5.19):** RC-System 7 „CRSF aus WM-Master“ (Lua: Funk, Betrieb „Funk (WM-Master)“). Ein ELRS-Empfänger mit Wilhelms ELRS-Fork (`-DWMESPNOW`, Protokoll v5) ist selbst der Master und schickt Kanäle, Lua und Schaltbefehle per ESP-NOW direkt an das Modul, ohne Kabel und ohne CRSF-Link. Bis zu 4 Module je Master.
  - Im WebUI die **ELRS-Bindephrase** wie beim Empfänger eintragen. Das Modul rechnet daraus die Bindungs-UID (MD5 wie ELRS) und speichert nur die UID.
  - Den WLAN-Kanal des Masters sucht das Modul selbst (Kanal 1 bis 13, Vorgabe beim Master Kanal 1). Solange jemand am WLAN des Moduls hängt, wird nicht gesucht.
  - Meldet der Master „ELRS-Link weg“ oder kommt 100 ms nichts, gibt das Modul keine Kanäle mehr aus (Failsafe). Funk sendet mit 6 Mbit/s wie Wilhelms Master.
  - Reiter Funk zeigt Master, Platz (Alias 0xD0 bis 0xD3), RSSI, ELRS-Link und UID. Lua „Verbindung“: „suche Master, K…“ bzw. „Platz 1 K1 ok“.
- Verlust beim WM-Master aus den Folgenummern der Abfragen gezählt (vorher 100 minus Abfragen pro Sekunde; Wilhelms Master fragt aber etwas seltener als 100-mal ab, die Anzeige war zu hoch). Hardware-Test: bei 20 cm Abstand stabil und ohne Verzögerung, bei 1,5 m nur −81 dBm (WLAN-Antenne des Empfängers).
- Unser eigener Funk (Zentrale/Teilnehmer) bleibt unverändert. **Pilot, noch nicht auf Hardware getestet.**

## v1.33 (RC_Common 1.10.2)
- **WLAN bleibt am Windows-Laptop verbunden (RC_Common 1.10.2):** Das Modul meldet sich beim Verbinden nicht mehr als Router (DHCP ohne Gateway und DNS). Vorher trug Windows 10/11 das Modul als Weg ins Internet ein und trennte nach einigen Minuten, erst Neuverbinden half.
- **Kein langer Hänger mehr, wenn ein Gerät aus dem WLAN fällt:** Die Hauptseite wird mit 3 s Zeitlimit gesendet (vorher bis zu 17 s Stillstand, `errno 11` im Log).
- Gleicher Fix wie Sound-Basis v7.46, dort auf Hardware getestet. In diesem Modul noch nicht auf Hardware getestet.

## v1.32 (RC_Common 1.10.1)
- **Aufgeräumt (RC_Common 1.10.1), keine neue Funktion:** In der CRSF-Bibliothek rund 300 Zeilen ungenutzter Code und auskommentierte Debug-Ausgaben entfernt. Die S.Port-Datei heißt jetzt `sport_bus` statt `sport_lipo`, weil sie seit 1.9.0 den ganzen Bus abfragt.
- Hilfetext zu „LiPo Quelle“: gilt für Pack 1, weitere Packs zählen hoch.
- Noch nicht auf Hardware getestet.

## v1.31 (RC_Common 1.10.0)
- **Funk schneller und robuster (RC_Common 1.10.0, Ideen aus Wilhelm Meiers ESP-NOW-Protokoll v5):**
  - **Bündel:** Mehrere CRSF-Frames (Kanäle, Telemetrie, Lua) fahren in einem Funkpaket. Ein Kanal-Frame schickt sofort, sonst nach spätestens 3 ms. Ältere Gegenstellen (vor RC_Common 1.10.0 bzw. CRSF-Link vor v0.5.0) bekommen weiter ein Paket je Frame, alles bleibt kompatibel.
  - **ELRS-Link-Status:** Als Zentrale wertet das Modul die Link-Statistik des Empfängers aus und schickt mit, ob der ELRS-Link steht. Als Teilnehmer gibt es bei „ELRS-Link weg“ keine Kanäle mehr aus und geht sofort in seinen Failsafe. Ohne Link-Statistik (kein ELRS) bleibt alles wie bisher.
  - **Selbstheilung:** 200 ms ohne Sende-Quittung oder 50 Sendefehler hintereinander = ESP-NOW-Neustart.
  - `/api/funk` zeigt `elrs` (0 unbekannt, 1 steht, 2 weg), `restarts`, Bündel raus/rein und je Gegenstelle `bundle`.
- Ohne Funk-Rolle ändert sich nichts. Noch nicht auf Hardware getestet.

## v1.30 (RC_Common 1.9.3)
- **S.Port wie bei FrSky (aus der Sound-Basis v7.40–v7.43):** Das Modul pollt jede ID, die am S.Port-Bus antwortet, nicht mehr nur die zwei LiPo-IDs. Mehrere Sensoren an einer Leitung funktionieren wie an einem FrSky-Empfänger.
- **Bis zu 6 LiPo-Sensoren:** „LiPo Sensor 1/2“ bleiben Pack 1/2, jeder weitere FLVSS mit eigener ID bekommt einen eigenen Pack mit eigener Zellen-Quelle (Basis + Pack-Nummer).
- **Weitere Sensoren:** S.Port-GPS (Position, Höhe, Geschwindigkeit, Kurs, Satelliten; Vorrang vor einem NMEA-GPS), Vario, FAS (Spannung, Strom, Tank), Drehzahl, Temperatur T1/T2 (Quelle 10), Fahrtmesser. Telemetrie reihum, höchstens 2 Frames je 100 ms.
- **Fix Lua-Menü (CRSF_ESP32 1.2.3):** Ordner werden in Chunks gesendet. Ein großer Ordner passte nicht ins 64-Byte-Paket und führte in der Sound-Basis zur Neustart-Schleife beim Laden des Lua.
- Weboberfläche: Reiter LiPo und Debug zeigen alle erkannten Packs mit ID, die S.Port-Diagnose zeigt „Telemetrie aus dem S.Port“ und den Bus-Scan.
- In der Sound-Basis auf Hardware getestet (2 FLVSS + GPS-Koordinator an einer Leitung). Im Multiswitch-Sound noch nicht auf Hardware getestet.

## v1.29
- **Alte Reste der früheren Sound-Oberfläche entfernt.** Im Seitencode lag noch ein unsichtbarer Block der alten Sound-Seite, doppelt zum Schaltteil: zweite RC-System-Karte, MKan-/SBUS-Gruppenkarten des Soundteils, ein kompletter zweiter WLAN-Bereich (WiFi-Einstellungen, dauerhaft an, WLAN jetzt, automatisch), eine zweite OTA-Karte, Export/Import des Soundteils und die Debug-Karten GPS, CRSF und Konfiguration. Nichts davon war sichtbar, alles ist über die Reiter des Schaltteils weiter erreichbar.
- Weiterhin in die Reiter verschoben werden nur noch die Sound-Karten, die gebraucht werden: Sound-Adresse bzw. Sound-Einkanal (RC-System), Sicherung auf der SD-Karte (WiFi), BUS Kanäle, WAV Dateien und S.Port Diagnose (Debug).
- Unbenutzte Funktionen entfernt (u. a. `fillSelFlat`, leeres `saveRc`, alter IP-Alias `AP_IP_STR`).
- Kartentitel ohne alte Versionshinweise („NEU v2.00“, „NEU v2.02“, „v4.06:“), Platine ohne „NEU“-Schild. Hinweis in der S.Port-Diagnose zeigt auf den Reiter LiPo statt auf „Seite 12“.
- Funktion, API und Lua-Menü unverändert. Noch nicht auf Hardware getestet.

## v1.28
- **Motor und Sounds nur noch über den Bus (SBUS oder CRSF), wie beim Sound Mini.** Die PWM- und Pin-Eingänge der Sound-Basis hat diese Platine nie gehabt; ausgewertet wurden sie schon seit v1.00 nicht. Jetzt sind auch die Reste weg:
  - Reiter Motor: Karte „Voreinstellungen“ (SBUS, PWM, PIN) entfernt. Die drei Knöpfe hatten in dieser Firmware keine Funktion.
  - Quellen-Listen (Motor, Sounds, Motorspeed) sind fest: BUS Kanal Low/High, Einkanal, MKan, Dauerbetrieb, Deaktiviert. Beim Laden der Seite erscheinen keine PWM-/Pin-Einträge mehr.
  - Alte Quellwerte PWM/Pin (40–65) und eine PWM-Speed-Quelle (20–25) aus früheren Einstellungen oder Sicherungen werden beim Start und beim Import zu „Deaktiviert“ (Meldung im seriellen Monitor).
  - Versteckte Karten im Seitencode entfernt (Hardware Config V1/V2/V3, PWM Einstellungen, PWM Pins, alte Port-B/C-Karte mit den Pins der klassischen ESP32-Platine). `/api/sconfig` und `/api/debug` liefern keine Felder `hw_config`, `pwm_min`/`pwm_max` und `pwm` mehr.
- Lua-Menü unverändert (gleiche Feld-Nummern). PWM der Ausgänge (Dimmen) ist davon nicht betroffen. Gilt auch für die Platine RC-Sound-SD.
- Noch nicht auf Hardware getestet.

## v1.27
- **Soundausgabe auf den neuen I2S-Treiber umgestellt** (`driver/i2s_std.h` statt `driver/i2s.h`). Espressif hat den alten Treiber mit ESP-IDF 5.0 abgekündigt und entfernt ihn in ESP-IDF 6.0 ganz, der kommende Arduino-Core 4.0 könnte die Firmware sonst nicht mehr bauen. Einstellungen unverändert: Philips-I2S, 16 Bit Stereo, 44,1 kHz, DMA 8 × 256, Stille bei Leerlauf. Nur `XT_I2S_Audio` geändert; Mischer, Ausblenden, Schleifen und SD-Nachladen sind gleich geblieben.
- Kein MCLK-Ausgang mehr, auch nicht versehentlich auf GPIO0. MAX98357A und PCM5102A (SCK auf GND) brauchen keinen.
- Platinenwahl (RC-Sound-SD) stellt die I2S-Pins weiter nach dem Start um, jetzt über `i2s_channel_reconfig_std_gpio`.
- Noch nicht auf Hardware getestet (Hörtest nötig).

## v1.26
- **Kein Knacken mehr beim Stoppen:** Ein Sound im Tippbetrieb (Taster losgelassen) und der Motor-Loop beim Abstellen werden jetzt in etwa 6 ms (256 Samples) ausgeblendet statt mitten in der Welle abgeschnitten. Neu `StopFade()` in `XT_I2S_Audio`; `Stop()` bleibt für Umbelegen/Neuladen hart. Idee aus Ziege-One ESP32-RC-Sound V0.42.
- **Nahtlose Schleife:** Am Dateiende einer Schleife (Loop-Sound, Motor-Loop, Wiederholungen) kam bisher ein Null-Sample in den Mix, und an der Schleifenstelle fehlten zwei Samples. Bei lauten Loops war das als leises Ticken bei jedem Durchlauf hörbar. Jetzt spult `NextSample()` sofort zurück und schließt das erste Sample direkt an das letzte an, auch bei 22,05 kHz und Motor-Drehzahl (Interpolation läuft durch). Idee aus Ziege-One V0.42.
- Das normale Ende einer Datei zählt nicht mehr als SD-Unterlauf auf der Debug-Seite.
- Host-Test (Mischer mit Testdateien): Schleife ohne Sprung bei 44,1 und 22,05 kHz, Ausblenden 256 Samples, Wiederholungen zählen richtig. Gleich in allen Soundmodulen. Noch nicht auf Hardware getestet.

## v1.25 (RC_Common 1.8.1)
- **Fix Lua-Menü (RC_Common 1.8.1):** Die Auswahlfelder „LiPo Sensor 1/2“ (28 Physical IDs) ergeben eine 320 Byte lange Antwort, der Puffer in CRSF_ESP32 hatte nur 256 Byte. Bei jedem Laden des Lua-Menüs schrieb die Firmware über das Pufferende und zerstörte Speicher, auch wenn die Felder ausgeblendet waren (seit RC_Common 1.6.0). Folgen z. B. beim CRSF-Router: „WLAN jetzt“ zeigte „ID 2 (A1)“ statt Ein/Aus, WLAN ging nicht an. Puffer jetzt 512 Byte mit Längenprüfung, INFO-Felder auf 64 Byte begrenzt, Host-Test mit den echten LiPo-Optionen.
- Auf Hardware getestet (13.12.2026).

## v1.24
- Failsafe je Ausgang, gleich wie RC-Multiswitch v5.12: bei Signalverlust Aus (Werkseinstellung, wie bisher), Halten (letzter Zustand mit Blinken und PWM), An, Blinken langsam (500/500 ms), Blinken schnell (100/100 ms) oder Blitz (100/900 ms), jeweils mit eigenem PWM-Wert.
- Leck-Aktion je Ausgang (wenn ein UART die Rolle Leck hat): Keine Wirkung (Werkseinstellung), An (z. B. Lenzpumpe), Blinken langsam/schnell, Blitz (z. B. Warnlicht) oder Aus (z. B. Motor-Relais), mit eigenem PWM-Wert. Wirkt immer, auch ohne Signal, und hat Vorrang vor dem Failsafe. Nachlauf nach dem Trocknen 0–250 s (Werkseinstellung 30 s). Reihenfolge: Test-Schalter > Leck > Failsafe > Normalbetrieb.
- PWM-Quelle „RC-Kanal 1–16“ in Web-UI und Lua (PWM Modus „RC-Kanal“ + Feld „PWM Kanal“) wählbar und auf 0–255 begrenzt (vorher ergab das CRSF-Minimum fast volle Helligkeit).
- SBUS: ohne Frames nach 1 s Failsafe (vorher 10 s). CRSF bleibt bei 2 s.
- Lua neu: 89 „PWM Kanal“, 90 „Failsafe“, 91 „Failsafe PWM“, 92 „Bei Leck“, 93 „Leck PWM“ (Ordner Ausgaenge), 94 „Leck Nachlauf“ (Ordner UART B/C). NVS `fsm0-7`, `fsv0-7`, `lkm0-7`, `lkv0-7`, `lknl`; Export/Import nimmt sie mit. Der Soundteil ist unverändert.
- Auf Hardware getestet (13.12.2026).

## v1.23
- UART B/C: neue Rolle „Leck“ für einen Leckagesensor (Wasserfühler, z. B. Seeed Grove Water Sensor), gleich wie im RC-Multiswitch v5.11 (RC_Common 1.8.0). Fühler-Signal an RX, GND an GND, +5V des Ports nie anschließen. Versorgung „Ohne VCC“ (interner Pull-up) oder „TX als VCC“ (Fühler-VCC an TX, empfindlicher). Auf Pins mit ADC entscheidet eine einstellbare Spannungsschwelle (Werkseinstellung 2,5 V), sonst der Logikpegel.
- Alarm nach 1–30 s nass (Werkseinstellung 3 s). Telemetrie als CRSF-Temperatur-Frame, Quelle „Leck Telemetrie ID“ (Werkseinstellung 5): Wert 1 = Alarm (0/100), Wert 2 = gerade nass (0/100).
- Lua: Ordner „UART B/C“, Felder 83–88 (Versorgung, Alarm nach, Telemetrie ID, Status, testen, Schwelle), nur sichtbar bei Rolle Leck. Web-UI: Karte „UART B/C“ im Reiter RC-System mit Live-Status, Diagnose im Debug. NVS `lkmode lksec lktid lkthr`.
- Firmware-Update per WLAN: Sperre „Firmware-Update läuft“ mit Erfolgsmeldung jetzt aus dem gemeinsamen RC_Common (gleich in allen Modulen), Sound-Pause wie bisher.
- Noch nicht auf Hardware getestet.

## v1.22
- **Neu: dieselbe Firmware läuft auch auf der Platine RC-Sound-SD-ESP32-S3** (ESP32-S3-Zero, microSD, PCM5102A, TPA3118, nur Sound ohne Ausgänge).
- Neue Einstellung „Platine“: Web-UI Reiter RC-System, Karte „Platine“, oder Lua Global > „Platine (Neustart)“ (Feld 82). Wirkt nach einem Neustart und bleibt bei der Werkseinstellung erhalten.
- Ohne gespeicherte Wahl erkennt das Modul die Platine am Flash: ESP32-S3-Zero (4 MB) = RC-Sound-SD, DevKitC-1 (8/16 MB) = Multiswitch-Sound. Bestehende Module bleiben dadurch beim Multiswitch-Sound.
- RC-Sound-SD: UART A RX 44 / TX 43, UART B RX 7 / TX 8, UART C RX 5 / TX 6, I2S BCLK 3 / LRCK 4 / DOUT 2, microSD wie bisher (CS 10, MOSI 11, SCK 12, MISO 13), Status-LED WS2812 an IO21 (Farbfolge RGB). Gerätename „Sound-SD S3“.
- RC-Sound-SD hat keine Ausgänge: Reiter „Ausgänge“, Ausgangs-Kacheln und Lua-Ordner „Ausgaenge“ sind ausgeblendet, die Ausgangs-Pins werden nicht angesteuert. Schalt-Adresse, Kanäle und MKan-Gruppen bleiben, weil sie die Sounds auslösen.
- Version zeigt die Platine („v1.22 S3 Kombi“ bzw. „v1.22 Sound-SD“). Prüfstand mit zweiter Variante „RC-Sound-SD (S3-Zero)“.
- Noch nicht auf Hardware getestet.

## v1.21
- **Absturz-Schleife beim Abspielen behoben (Vorbeugung).** Auf der Platine startete das Modul alle paar Sekunden neu (Watchdog, „Guru Meditation“), dadurch brach auch das WLAN ab. Im Absturzlog stand ein Stack-Überlauf im Sound-Mischer.
- Die drei Sound-Tasks (Mischer, I2S-Ausgabe, SD-Leser) haben jetzt 8 KB statt 4 KB Stack. Der 512-Byte-Mischpuffer liegt fest im RAM statt auf dem Stack.
- Hängt die I2S-Ausgabe, meldet das Modul den Fehler nur noch einmal (statt einer Zeile je Block) und pausiert kurz. Ist sie wieder frei, steht im Log, wie viele Blöcke betroffen waren.
- Noch nicht auf Hardware getestet.

## v1.20 (RC_Common 1.7.0)
- **Werkseinstellung neu, gleich in allen Modulen.** Löscht alle Einstellungen von Schalt- und Soundteil (Ausgänge, Adressen, Gruppen 1–3, Sound-Zuordnung, Sound-Namen, Lautstärken, Motor, UART B/C, WLAN, Gerätename, Funk-Kopplung) und startet neu. Der LED-Pin (IO48/IO38), die Backups und die Sound-Dateien auf der SD-Karte bleiben.
- Haken „Auch alle Sound-Dateien löschen“ (Web) bzw. Lua „Sounds mitloeschen“: löscht zusätzlich alle `.wav` im Hauptverzeichnis der SD-Karte.
- Vorher legt das Modul eine Rückhol-Kopie der Einstellungen an. „Letzten Reset rückgängig“ (Web) bzw. Lua „Reset rueckgaengig“ spielt sie zurück (gelöschte Sounds nicht).
- Web-UI: Karte „Werkseinstellungen“ mit Rückfrage im Fenster. Der alte Aufruf `/api/reset` und der wirkungslose Knopf „Werkseinstellung“ bei den Sound-Voreinstellungen entfallen.
- Lua: neuer Ordner „Werkseinstellung“ (Felder 78–81). „Zuruecksetzen“ erst auf „Sicher?“, dann innerhalb von 10 s auf „JA, jetzt“.
- BOOT-Taste zählt jetzt beim Loslassen: 2–5 s = WLAN an/aus, 10–15 s = Werkseinstellung (Sounds bleiben), über 15 s = nichts. Die LED zeigt beim Halten blau, rot blinkend, rot.
- Noch nicht auf Hardware getestet.

## v1.19
- **Firmware-Update per WLAN sicherer.** Während des Uploads ist die Web-Seite gesperrt („Firmware-Update läuft, bitte warten“) und schickt keine anderen Anfragen mehr (Statusabfragen, Klicks). Der Webserver des Moduls kann während des Uploads nichts anderes beantworten; parallele Anfragen ließen das Update abbrechen.
- Vor dem Upload hält das Modul alle Sounds an und schließt die Dateien (`/api/otaprep`), damit WLAN-Empfang und Flash-Schreiben allein laufen. Bei einem Fehlschlag gibt die Seite den Sound wieder frei, spätestens nach 3 Minuten tut es das Modul selbst.
- Das Komplett-Image (`…merged.bin`, größer als der Update-Bereich) wird schon im Browser abgelehnt, mit Hinweis auf die richtige Datei (`esp32s3-app.bin`).
- Debug-Seite: Laufzeit, letzter Neustart-Grund (z. B. „Spannungseinbruch (Brownout)“) und kleinster freier Speicher.
- Hinweis: Das wirkt erst bei Updates, die von v1.19 aus gestartet werden. Den Schritt auf v1.19 am besten per USB (Web-Flasher) oder per WLAN ohne Klicken während des Uploads.
- Noch nicht auf Hardware getestet.

## v1.18
- **Neu: MKan-Gruppe 3.** Zu den Gruppen 1 und 2 kommt eine dritte, gleich aufgebaute Gruppe: eigene CRSF-Gruppenadresse (255 = aus), bei SBUS eigener Kanal und Modus (Normal, WM0–WM3). Damit gibt es 24 statt 16 MKan-Schaltbits (Gruppe 3 = MKan 17–24).
- Ausgänge: neue Quelle „MKan3“ (Bit 1–8) im Lua und in der Web-UI. Sounds und Motor: Quelle „MKan“ geht jetzt bis Nr. 24.
- Lua, Ordner „Einstellungen“: „Gruppenadr. 3“, „SBUS Gruppe3 Kanal“, „SBUS Gruppe3 Modus“ (Felder 75–77, die bisherigen Feldnummern bleiben gleich). Web-UI: Gruppe 3 bei den MKan-Gruppen.
- Gespeichert im NVS (`gadr2`, `gch2`, `gmod2`), auch im Export/Import. Ältere Sicherungen lassen sich weiter laden, Gruppe 3 ist dann aus.
- Noch nicht auf Hardware getestet.

## v1.17 (RC_Common 1.6.0)
- LiPo-Sensoren (FrSky FLVSS/MLVSS an einem Port mit Rolle S.Port) einstellbar: „LiPo Sensor 1“ und „LiPo Sensor 2“ wählen die Physical ID (ID 1–28, Werkseinstellung ID 2 = A1 und ID 3 = 22), „LiPo Quelle“ die Nummer der Zellspannungen im Sender (1+2 bis 15+16, Werkseinstellung 1+2). Haben mehrere Module LiPo-Sensoren, bekommt jedes Modul eine eigene Quelle, sonst überschreiben sich die Werte im Sender. Gleich in allen Modulen (RC_Common 1.6.0).
- Lua: Ordner „UART B/C“, Felder 72–74, nur sichtbar, wenn UART B oder C S.Port ist. Web-UI Reiter „LiPo“: die IDs sind jetzt eine Auswahl statt Hex-Eingabe, dazu „LiPo Quelle“. Wirkt sofort. NVS `spsrc` (Soundteil) neu, auch im Export/Import.
- Noch nicht auf Hardware getestet.

## v1.16
- **Neu: WAV-Prüfung beim Hochladen.** Die Weboberfläche liest den Dateianfang schon im Browser und lehnt Dateien ab, die das Modul nicht abspielen kann: MP3 mit .wav-Endung, keine WAV-Datei, komprimiert (z. B. ADPCM), 24/32 Bit, mehr als 2 Kanäle, über 48 kHz, zu groß für den freien Speicher. Die Meldung nennt den Grund und verweist auf den Sound-Aufbereiter. Hinweise (Datei wird trotzdem gespeichert) bei Stereo, über 22,05 kHz, 8 Bit oder abgeschnittener Datei. Das Modul prüft beim Empfang noch einmal (`wav_check.h`); eine vorhandene Datei gleichen Namens wird erst gelöscht, wenn der neue WAV-Kopf in Ordnung ist. Idee aus der Ziege-One-Firmware V0.42.
- **Neu: Löschschutz.** Im Tab „Speicher“ zeigt eine Datei, die noch auf einem Platz liegt, „Belegt“ statt „Löschen“. Ein Klick nennt die Plätze („Wird noch verwendet von: …“); gelöscht wird nur über „Plätze leeren und löschen“. Auch `/api/sounddelete` lehnt eine belegte Datei ohne `force=1` ab (Fehler `in_use`).
- Zeigt ein Platz auf eine fehlende Datei, steht oben unter „Zuordnung“ ein roter Hinweis, die Auswahl ist rot umrandet.
- Gleich in allen Soundmodulen. Keine neuen Lua-Felder.
- Noch nicht auf Hardware getestet.

## v1.15
- Fix: Lua-Feld „Version“ zeigte fest „v1.11“. Jetzt kommt die Anzeige aus derselben Versionsnummer wie Web-UI und CRSF „Parameter Version Number“; der Build bricht ab, wenn beide nicht zusammenpassen.

## v1.14
- Fix: Lua-Ordner „Sound-Zuordnung“: Die Auswahl „Datei“ übernimmt die gewählte Datei jetzt sichtbar. Bisher stand die aktuelle Datei vorne in der Liste; nach der Auswahl hat das Modul neu sortiert, das ELRS-Lua behält aber seine alte Liste und zeigte darum wieder den alten Namen (die Zuordnung wirkte „nicht übernommen“, ein zweiter Versuch konnte eine falsche Datei treffen). Jetzt bleibt die Liste immer alphabetisch und jede Datei auf ihrer Position. Fehlt die aktuelle Datei oder passt sie nicht mehr in die Liste (max. 20 Dateien / 200 Zeichen), steht sie ganz hinten. Gleich in allen Soundmodulen.

## v1.13
- Fix: Der I2S-Treiber hat den Master-Takt (MCLK) auf GPIO0 gelegt, den BOOT-Taster (Strapping-Pin). Jetzt wird kein MCLK mehr ausgegeben (`mck_io_num = I2S_PIN_NO_CHANGE`, wie im Sound Mini). Der PCM5102A braucht keinen MCLK.

## v1.12
- Mischer repariert: Kanal-Maske (negatives Sample zerstörte den anderen Kanal), Begrenzer statt Verzerrer, Volumen über 100 % kippt nicht mehr über, lineare Interpolation bei anderen Abtastraten und Motor-Drehzahl, 8-Bit-WAV richtig gelesen.

## v1.11 (RC_Common 1.5.2)
- Lua: statt acht Ordnern „Ausgang 1“ bis „Ausgang 8“ ein Ordner „Ausgaenge“ mit Auswahl „Ausgang Nr“ (1–8), darunter Name, Quelle, Nr, Blink, AN, AUS, PWM Modus, Festwert, Test. Gleiches Prinzip wie Ordner „Sounds“ und RC-Multiswitch v5.05. 71 statt 132 Felder, das Menü lädt schneller.
- Neue Feld-IDs: Ausgaenge 5–15, WLAN 16–19, UART B/C 20–24, Motor 25–37, Einstellungen 38–49, Gerätename 50, Sounds 51–58, Sound-Zuordnung 59–62, LED Farbfolge 63, Funk 64–71. NVS und Web-UI unverändert; der Sender lädt das Menü nach dem Update neu.

## v1.10 (RC_Common 1.5.2)
- Neu: Funk (ESP-NOW) wie RC-Multiswitch v5.04. RC-System 5 = „CRSF + Funk senden (Zentrale)“, 6 = „CRSF aus Funk (Teilnehmer)“, UART A bleibt dann frei. Web-UI: Karte „Funk“ im Reiter RC-System, Reiter „Funk“ mit Verbindungsanzeige, Hinweis auf der Übersicht. Lua: Ordner „Funk“ (Felder 125–132). Status-LED: zweite Zentrale = Konfigurationsfehler.
- Lua: statt einzelner Ordner „Sound 1“ … „Sound n“ ein Ordner „Sounds“ mit Auswahl „Sound Nr“ für alle 24 Sounds (gleich in allen Soundmodulen). Feld-IDs ab 112 neu: Sounds 112–119, Sound-Zuordnung 120–123, LED Farbfolge 124.
- Entfällt: Einstellung „Sounds im Lua-Menü“ (Karte Kombimodul, NVS `luasnd`).
- Modul-Adresse aus der Web-UI wirkt sofort (CRSF und Funk).

## v1.09
- Fix: Lua „LED Farbfolge“ hatte dieselbe Feld-ID 86 wie der Ordner „Motor“. Das Feld hat jetzt eine eigene ID hinter der Sound-Zuordnung und steht weiter im Ordner „Global“.

## v1.08 (RC_Common 1.4.0)
- Status-LED mit demselben Farbschema wie alle Module (grün langsam = OK, rot schnell = Failsafe, rot Aufblitzen = kein Signal, blau Doppelblitz = doppelte Adresse, violett = WLAN an).
- Lua Global > „LED Farbfolge“ (NVS `ledrgb`, Vorgabe GRB für den DevKitC-1).
- BOOT-Taster 2 s halten (vorher 3 s) schaltet das WLAN.

## v1.07
- Sound-Dateien behalten ihren Namen (Umlaute/Leerzeichen ersetzt). Die Zuordnung Datei → Platz steht in der Konfiguration (`sound_map.h`).
- Neuer Web-Tab „Speicher“ mit Auswahlliste je Platz, Lua-Ordner „Sound-Zuordnung“.

## v1.06
- Lua zeigt das RC-System nur noch an. Umstellen auf SBUS geht nur in der Web-UI (per Lua hätte man sich das Lua selbst abgeschaltet).

## v1.05 (RC_Common 1.3.0)
- Fix: lange Lua-Auswahlfelder kommen Chunk für Chunk, das ELRS-Lua zeigt sie vollständig.
- Ordnernamen zeigen den aktuellen Wert, unpassende Felder werden ausgeblendet (Feld-IDs bleiben).
- Versionszeile im Lua zeigt die richtige Version (vorher „v1.00“).

## v1.04
- SD-Karte als USB-Laufwerk am PC (`usb_drive.cpp`). Braucht in der Arduino IDE „USB Mode: USB-OTG (TinyUSB)“.

## v1.03
- Lua: „PWM Festwert“ bleibt bei MWprop ein gesperrtes Zahlenfeld statt Info-Feld.

## v1.02
- Lua: Sound-Kanal-Felder bleiben bei Aus/Dauer gesperrte Zahlenfelder statt Info „Deaktiviert“.

## v1.01
- Baut auch mit esp32-Core 3.3.x (`BOOT_PIN` heißt jetzt `BOOT_BTN_PIN`).

## v1.00
- Zusammenführung von RC-Multiswitch-ESP32-S3 v4.06 (Schaltteil) und ESP32-Sound-Basis_Ziege-One v7.21 (Soundteil) in einer Firmware.
- Zwei Adressen: „Switch Addr“ (Ausgänge, zugleich CRSF-Geräteadresse) und „Sound-Adresse“ (Einkanal-Sounds).
- Status-LED in der Web-UI wählbar: IO48 (DevKitC-1 v1.0, Vorgabe) oder IO38 (v1.1).
- Lua zeigt 8 Sounds, in der Web-UI auf 12/16/20/23 erhöhbar (Grenze 255 Lua-Felder). In der Web-UI immer alle 24.
- Eigener Name je Sound und je Ausgang (16 Zeichen).
- Export, Flash-Backup und SD-Sicherung enthalten beide Teile. Alte Sicherungen von Multiswitch oder Sound-Basis lassen sich einspielen.
