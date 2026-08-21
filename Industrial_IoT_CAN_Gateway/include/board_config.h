#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

// --- UART & DEBUG ---
#define DEBUG_BAUD_RATE    115200

// --- CAN BUS / TWAI (ESP32-C6 natív lábak) ---
#define CAN_TX_PIN         GPIO_NUM_5
#define CAN_RX_PIN         GPIO_NUM_4

// --- RS-485 / MODBUS RTU ---
#define RS485_TX_PIN       GPIO_NUM_16
#define RS485_RX_PIN       GPIO_NUM_17
#define RS485_RTS_PIN      GPIO_NUM_15  // DE/RE Direction Control Pin

// --- STATUS LED (C6 DevKit-en általában GPIO 8 vagy GPIO 15 az RGB/LED) ---
#define STATUS_LED_PIN     GPIO_NUM_8

#endif // BOARD_CONFIG_H