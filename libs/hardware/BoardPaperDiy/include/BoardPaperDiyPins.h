#pragma once

// M5Stack PaperDIY Complete Kit (SKU: K159-B) parallel-EPD pin map.
//
// Sources: M5Stack PaperDIY docs (docs.m5stack.com/en/core/PaperDIY_Complete_Kit)
// and M5GFX autodetect (board_M5PaperDIY in src/M5GFX.cpp). Same 8-bit parallel
// bus wiring to the 4.7" 960x540 ET047TC1 panel as PaperS3, with main EPD power
// gated by M5PM1 GPIO2 (EPD_PWR) and boost enable on ESP32-S3 GPIO46 (BST_EN).

// ET047TC1 8-bit parallel data bus, D0..D7.
#define PAPERDIY_EP_D0 6
#define PAPERDIY_EP_D1 14
#define PAPERDIY_EP_D2 7
#define PAPERDIY_EP_D3 12
#define PAPERDIY_EP_D4 9
#define PAPERDIY_EP_D5 11
#define PAPERDIY_EP_D6 8
#define PAPERDIY_EP_D7 10

// Row/frame timing + boost power enable.
#define PAPERDIY_EP_SPH 13  // XSTL: start pulse, horizontal
#define PAPERDIY_EP_CL 16   // XCL: pixel clock
#define PAPERDIY_EP_LE 15   // XLE: latch enable
#define PAPERDIY_EP_SPV 17  // start pulse, vertical
#define PAPERDIY_EP_CKV 18  // vertical clock
#define PAPERDIY_EP_OE 45   // output enable
#define PAPERDIY_EP_PWR 46  // BST_EN: e-paper boost circuit enable
