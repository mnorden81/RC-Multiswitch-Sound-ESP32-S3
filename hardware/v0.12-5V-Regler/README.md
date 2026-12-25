# RC-Multiswitch-Sound-ESP32-S3 – Variante v0.12 mit 5-V-Regler

Gleiche Platine wie v0.11 (Ordner `hardware/`: XT30-Stecker CN2, 470-Ohm-Widerstaende R17-R22 in allen UART-RX/TX), zusaetzlich:

- **U3 = Traco TSR 1-2450** (Eingang 6,5-36 V, Ausgang 5 V / 1 A, 3 Pins im 2,54-mm-Raster, Pinbelegung wie 7805: 1 Vin, 2 GND, 3 Vout).
  Pinkompatibler Ersatz: Recom R-78K5.0-1.0. Ein externer Kondensator ist laut Datenblatt nicht noetig (C1 470 uF liegt schon an VLOAD).
  U3 sitzt stehend rechts neben C1, unter D1 (C1 dafuer 1,5 mm nach links).
- **+5V kommt jetzt aus VLOAD** (XT30) und versorgt ESP32, PCM5102A und die +5V-Pins von Port B/C (J5/J6).
- **CN1 Pin 2 (+5V vom Empfaenger) ist nicht angeschlossen.** Empfaenger-BEC und Modul werden nie parallel gespeist. An CN1 werden nur noch GND, RX und TX gebraucht.
- Platinengroesse unveraendert, vollstaendig geroutet, DRC: 0 offene Verbindungen, keine Abstandsfehler (Regel "VLOAD Abstand Logik": mindestens 1 mm zwischen VLOAD und Logik-Netzen). ERC: keine echten Fehler.

**Spannungsbereich:** Die Platine ist fuer 3S (9-12,6 V) bestueckt. Fuer 4S-6S (bis 25,2 V):
D1 P6KE15A gegen **P6KE30A** tauschen (P6KE15A leitet ab ca. 14 V und brennt bei 24 V durch),
das Verstaerkermodul (TPA3118-Modul HW-327) auf seine maximale Eingangsspannung pruefen und
die an J1 angeschlossenen Verbraucher fuer die hoehere Spannung auslegen. C1 (35 V) und U3 (36 V) passen.

Gehaeuse ist noch nicht angepasst (XT30, U3 ca. 10 mm hoch). Gerber vor einer Bestellung exportieren.
