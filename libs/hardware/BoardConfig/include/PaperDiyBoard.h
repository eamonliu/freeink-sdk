#pragma once

// M5Stack PaperDIY Complete Kit — board bring-up over the M5PM1 PMIC.
//
// PaperDIY routes EPD main power (PYG2 / GPIO2 = EPD_PWR), battery charging
// status (PYG3 / GPIO3 = CHG_STAT, active-low), battery voltage/power source,
// and the power button (PY_BTN) through the M5PM1 PMIC on I2C (SDA=41, SCL=42).
// Unlike Paper Mono, there is no M5IOE1 expander and no touch controller; the
// 4.7" 960x540 ET047TC1 display uses the 8-bit parallel bus (LgfxEpdDriver)
// with boost enable on ESP32-S3 GPIO46 (BST_EN).
//
// Everything funnels through ensureBooted() so whichever hardware manager runs
// first establishes the PMIC boot state idempotently.

#include <Arduino.h>

#include "M5Pm1.h"

namespace freeink {
namespace paperdiy {

inline bool ensureBooted() {
  static bool booted = false;
  if (booted) return true;
  booted = true;

  m5pm1::beginBus();
  m5pm1::clearWakeSource();
  m5pm1::configureAppPowerButton();

  // Enable battery charging over USB (PWR_CFG auto-clears on reset).
  m5pm1::updateReg(m5pm1::REG_PWR_CFG, 0, m5pm1::CHG_EN);

  // PM1 GPIO2 -> EPD_PWR: plain GPIO, push-pull output, HIGH.
  m5pm1::updateReg(m5pm1::REG_GPIO_FUNC0, static_cast<uint8_t>(0b11u << (2 * 2)), 0);
  m5pm1::updateReg(m5pm1::REG_GPIO_MODE, 0, m5pm1::GPIO2);
  m5pm1::updateReg(m5pm1::REG_GPIO_DRV, m5pm1::GPIO2, 0);
  m5pm1::updateReg(m5pm1::REG_GPIO_OUT, 0, m5pm1::GPIO2);

  // PM1 GPIO3 -> CHG_STAT (active-low): plain GPIO, input with pull-up.
  m5pm1::updateReg(m5pm1::REG_GPIO_FUNC0, static_cast<uint8_t>(0b11u << (3 * 2)), 0);
  m5pm1::updateReg(m5pm1::REG_GPIO_MODE, m5pm1::GPIO3, 0);
  m5pm1::updateReg(m5pm1::REG_GPIO_PULL0, static_cast<uint8_t>(0b11u << (3 * 2)),
                   static_cast<uint8_t>(0b01u << (3 * 2)));

  delay(10);
  return true;
}

inline bool setEpdPower(bool enabled) {
  ensureBooted();
  const bool ok = m5pm1::updateReg(m5pm1::REG_GPIO_OUT, enabled ? 0 : m5pm1::GPIO2, enabled ? m5pm1::GPIO2 : 0);
  if (enabled && ok) delay(10);
  return ok;
}

inline bool readChargingPin(bool* charging) {
  ensureBooted();
  uint8_t gpioIn = 0;
  if (!m5pm1::readReg(m5pm1::REG_GPIO_IN, &gpioIn)) return false;
  // CHG_STAT on PM1 GPIO3 is active-low (LOW = charging, HIGH = not charging).
  if (charging) *charging = (gpioIn & m5pm1::GPIO3) == 0;
  return true;
}

// Poll the PM1's power button (the event bit is read-clear in the PMIC).
// Returns true once per click. Rate-limited internally to avoid taxing the loop
// with paced I2C transactions to the firmware-emulated PY32 slave.
inline bool pollPowerButtonClicked(unsigned long nowMs) {
  static unsigned long lastPollMs = 0;
  constexpr unsigned long POLL_INTERVAL_MS = 250;
  if (nowMs - lastPollMs < POLL_INTERVAL_MS) return false;
  lastPollMs = nowMs;
  ensureBooted();
  uint8_t status = 0;
  if (!m5pm1::readButtonStatus(&status)) return false;
  return (status & m5pm1::BTN_EVENT) != 0;
}

}  // namespace paperdiy
}  // namespace freeink
