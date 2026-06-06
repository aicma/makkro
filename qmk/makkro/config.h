// makkro — config.h
// Most hardware configuration lives in info.json.
// Use this file for compile-time overrides only.
#pragma once

// ── Pin assignments ──────────────────────────────────────────────────────────
// All pin assignments are in info.json (matrix_pins, encoder.rotary, ws2812.pin).
// Change GP* numbers there to match your actual PCB routing.
//
// Quick reference (defaults):
//   Rows:    ROW1=GP4  ROW2=GP5  ROW3=GP6  ROW4=GP7
//   Cols:    COL1=GP8  COL2=GP9  COL3=GP10
//   ENC1:    A=GP0   B=GP1
//   ENC2:    A=GP2   B=GP3
//   ENC3:    A=GP26  B=GP27
//   LED:     GP28  (SK6812 / WS2812-compatible data line)

// ── RGB Matrix ───────────────────────────────────────────────────────────────
// Default startup mode: breathing animation
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_BREATHING
#define RGB_MATRIX_DEFAULT_HUE  128   // cyan-ish; 0–255
#define RGB_MATRIX_DEFAULT_SAT  255
#define RGB_MATRIX_DEFAULT_VAL  128   // 50 % brightness on startup
#define RGB_MATRIX_TIMEOUT      300000  // turn off after 5 min idle (ms)

// ── Encoder ──────────────────────────────────────────────────────────────────
#define ENCODER_RESOLUTION 4  // pulses per detent; adjust if encoder skips/doubles
