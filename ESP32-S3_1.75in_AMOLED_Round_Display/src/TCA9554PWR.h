#pragma once
// The 2.1" board used this expander for LCD reset, touch reset, SD D3 and the buzzer.
// On the Waveshare ESP32-S3-Touch-AMOLED-1.75 the TCA9554 pins are wired to RTC_INT,
// the PWR button, AXP2101 IRQ, QMI8658 INT and GPS reset, so we must NOT drive them as
// outputs. These are harmless no-op stubs so the shared UI code (buzzer calls) still builds.
#include <stdint.h>

#define Low   0
#define High  1
#define EXIO_PIN1 1
#define EXIO_PIN2 2
#define EXIO_PIN3 3
#define EXIO_PIN4 4
#define EXIO_PIN5 5
#define EXIO_PIN6 6
#define EXIO_PIN7 7
#define EXIO_PIN8 8

inline void TCA9554PWR_Init(uint8_t = 0x00) {}
inline void Set_EXIO(uint8_t, uint8_t) {}
inline void Mode_EXIO(uint8_t, uint8_t) {}
inline uint8_t Read_EXIO(uint8_t) { return 0; }
