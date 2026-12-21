🌐 **Γλώσσα / Language:** [English](README.md) | **Ελληνικά**

# GPSSensor Driver (Arduino Uno + NEO-6M)

## Επισκόπηση
Αντικειμενοστρεφής, non-blocking C++ driver για το GPS module **u-blox NEO-6M**.  
Σχεδιασμένος με `Stream&` dependency injection ώστε να μην εξαρτάται από συγκεκριμένη σειριακή θύρα και να μεταφέρεται εύκολα σε άλλους μικροελεγκτές (π.χ. HardwareSerial / STM32 για χρήση σε Formula Student).

## Δομή Αρχείων
- `GPS/GPSSensor.h` — Δηλώσεις κλάσεων (`GPSSensor` & `RTCData`)
- `GPS/GPSSensor.cpp` — Υλοποίηση του driver (non-blocking `update()` και getters)
- `GPS/GPS.ino` — Δοκιμαστικό sketch με non-blocking εκτύπωση μέσω `millis()`
- `wiring_diagram.jpg` — Διάγραμμα συνδεσμολογίας breadboard & διαιρέτη τάσης

## Απαιτούμενες Βιβλιοθήκες (Arduino Library Manager)
- **TinyGPSPlus** (by Mikal Hart)
- **AltSoftSerial** (by Paul Stoffregen)

## Συνδεσμολογία Υλικού (Arduino Uno)

| NEO-6M Pin | Arduino Uno Pin | Σημείωση |
| :--- | :--- | :--- |
| `VCC` | `5V` | Τροφοδοσία |
| `GND` | `GND` | Κοινή γείωση |
| `TX` | `D8` | `AltSoftSerial RX` (απευθείας σύνδεση) |
| `RX` | `D9` | `AltSoftSerial TX` μέσω διαιρέτη τάσης `1 kΩ / 2.2 kΩ` (~3.4V) |

![Διάγραμμα Συνδεσμολογίας](wiring_diagram.jpg)

## Οδηγίες Χρήσης
1. Άνοιξε το `GPS/GPS.ino` στο Arduino IDE.
2. Εγκατάστησε τις βιβλιοθήκες `TinyGPSPlus` και `AltSoftSerial` από τον Library Manager.
3. Κάνε Upload στο Arduino Uno.
4. Άνοιξε το **Serial Monitor** στα **`115200 baud`** (η επικοινωνία με το GPS γίνεται στα `9600 baud`).

## Ενδεικτικό Output
```text
Fix: YES | Sats: 8 | CordX: 38.021968 | CordY: 23.831237 | Speed: 0.02 km/h (0.01 m/s) | UTC: 21/12/2026 15:54:06
Fix: YES | Sats: 8 | CordX: 38.021965 | CordY: 23.831235 | Speed: 0.00 km/h (0.00 m/s) | UTC: 21/12/2026 15:54:11
Fix: YES | Sats: 8 | CordX: 38.021961 | CordY: 23.831232 | Speed: 0.00 km/h (0.00 m/s) | UTC: 21/12/2026 15:54:17
```
