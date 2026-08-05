#pragma once

// ============================================================================
// SERIAL
// ============================================================================
constexpr unsigned long SERIAL_BAUD_RATE = 9600;

// ============================================================================
// BUTTONS
// ============================================================================
constexpr int BUTTON_CYCLE_PIN = 22;
// ============================================================================
// COIN ACCEPTOR
// ============================================================================
constexpr int COIN_ACCEPTOR_PIN = 23;
constexpr int COIN_ENABLE_PIN   = 27;  // Relay module IN pin (controls 12V to coin acceptor)

// ============================================================================
// STATION LEDs
// ============================================================================
constexpr int LED_STATION_1_PIN = 2;
constexpr int LED_STATION_2_PIN = 4;
constexpr int LED_STATION_3_PIN = 5;

// ============================================================================
// STATION RELAYS (charging station power switches, active-low: LOW = relay ON)
// ============================================================================
constexpr int RELAY_STATION_1_PIN = 32;
constexpr int RELAY_STATION_2_PIN = 33;
constexpr int RELAY_STATION_3_PIN = 14;

// ============================================================================
// LCD DISPLAYS (ILI9341 x2 via SPI)
// ============================================================================
constexpr int LCD_SCK_PIN   = 18;
constexpr int LCD_MOSI_PIN  = 19;

constexpr int LCD1_CS_PIN   = 15;
constexpr int LCD1_DC_PIN   = 16;
constexpr int LCD1_RST_PIN  = 17;

constexpr int LCD2_CS_PIN   = 21;
constexpr int LCD2_DC_PIN   = 25;
constexpr int LCD2_RST_PIN  = 26;

// ============================================================================
// COMMUNICATION BUFFER
// ============================================================================
constexpr int COMM_RX_BUFFER_SIZE = 64;

// ============================================================================
// CONSOLE
// ============================================================================
constexpr int CONSOLE_BUFFER_SIZE = 64;
