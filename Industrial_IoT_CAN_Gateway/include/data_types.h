#ifndef DATA_TYPES_H
#define DATA_TYPES_H

#include <stdint.h>

// Thread-safe adatstruktúra a szenzor/motor adatoknak
typedef struct {
    uint32_t can_id;        // CAN Message ID
    uint16_t rpm;           // Motor/Eszköz fordulatszám
    float    temperature;   // Hőmérséklet érték (°C)
    uint16_t system_status; // Hibakódok / Státusz bitek
    uint32_t timestamp;     // Uptime ms-ben
} TelemetryData_t;

#endif // DATA_TYPES_H