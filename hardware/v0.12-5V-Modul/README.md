# RC-Multiswitch-Sound-ESP32-S3 – Variante v0.12 mit 5-V-Modul

Gleiche Platine wie v0.11 (Ordner `hardware/`: XT30-Stecker CN2, 470-Ohm-Widerstaende R17-R22 in allen UART-RX/TX), zusaetzlich:

- **U3 = fertiges Step-down-Modul 5-30 V -> 5 V fest** (Podazz, Bauform wie "Mini560": 17,5 x 12 x 4,5 mm, max. 3 A, laut Haendler besser unter 28 V).
  Footprint `Mod_DCDC_5V_Mini_17.5x12_THT` (Projektbibliothek): 4 Loecher 1,0 mm in den Ecken, von oben gesehen
  **IN+ oben links, IN- oben rechts, OUT+ unten links, OUT- unten rechts** (Bauteilseite des Moduls nach oben).
  Der Lochabstand **8,6 x 14,9 mm ist aus dem Produktfoto geschaetzt: vor der Bestellung mit dem Messschieber nachmessen** und im Footprint korrigieren.
  Montage: Modul flach auflegen und an den 4 Ecken mit kurzen Draht- oder Stiftleistenstuecken durchloeten.
- U3 sitzt rechts neben C1, D1 direkt darueber (2026-12-26: D1 und U3 2 mm Richtung ESP, C1 1 mm nach oben, damit die Port-Beschriftungen von J5/J6/CN4 frei lesbar sind). Die 12-V-Leitung zum Verstaerker laeuft auf der Unterseite (1,5 mm) zwischen D1 und dem Modul.
- CN1-Beschriftung: "- nc RX TX" (Pin 2 ist in v0.12 nicht belegt). Das Pluszeichen von C1 wurde entfernt, damit es nicht mit der CN1-Reihenfolge verwechselt wird; Plus von C1 = eckiges Pad, Minus = gefuellte Haelfte.
- **+5V kommt jetzt aus VLOAD** (XT30) und versorgt ESP32, PCM5102A und die +5V-Pins von Port B/C (J5/J6).
- **CN1 Pin 2 (+5V vom Empfaenger) ist nicht angeschlossen.** Empfaenger-BEC und Modul werden nie parallel gespeist. An CN1 werden nur noch GND, RX und TX gebraucht.
- Platinengroesse unveraendert, vollstaendig geroutet, DRC: 0 offene Verbindungen, keine Abstandsfehler (Regel "VLOAD Abstand Logik": mindestens 1 mm zwischen VLOAD und Logik-Netzen). ERC: keine echten Fehler.
- Bestueckungsdruck: "PORT A/B/C"-Ueberschriften entfernt (Platz), Beschriftung "UART A/B/C" und "Lautsprecher" am Rand bleibt.

**Spannungsbereich:** Die Platine ist fuer 3S (9-12,6 V) bestueckt. Fuer 4S-6S:
D1 P6KE15A gegen **P6KE30A** tauschen (P6KE15A leitet ab ca. 14 V und brennt bei 24 V durch),
das Verstaerkermodul (TPA3118-Modul HW-327) auf seine maximale Eingangsspannung pruefen und
die an J1 angeschlossenen Verbraucher fuer die hoehere Spannung auslegen. 6S voll (25,2 V) liegt nahe an der Modulgrenze (28-30 V).

Gehaeuse ist noch nicht angepasst (XT30). Gerber vor einer Bestellung exportieren.
