#include "Helpers.hpp"

// Returns true if the delay completed normally
// Returns false if aborted by user input
bool AbortableDelay(unsigned long ms) {
    unsigned long start = millis();
    while (millis() - start < ms) {
        if (Serial.available()) {
            // Clear buffer so next command behaves normally
            while (Serial.available()) Serial.read();
            return false; // aborted
        }
    }
    return true; // completed
}