#pragma once

// Full M5Stack Paper Mono (C153) radio rail power-off helper.
//
// The non-Lite Paper Mono includes a Semtech SX1262 LoRa module and an
// ST25R3916 NFC transceiver whose power/control lines sit behind the M5PM1
// PMIC and M5IOE1 I/O expander:
//   - LoRa power rail (LoRa_EN): M5PM1 GPIO2
//   - LoRa antenna switch (SX_ANT_SW): M5IOE1 IO2 (bit 1)
//   - LoRa reset (SX_NRST): M5IOE1 IO10 (bit 9)
//   - NFC power/enable (NFC_EN): M5IOE1 IO4 (bit 3)
//
// Because the M5PM1 retains GPIO/power registers across reflashes and soft
// resets, firmware explicitly drives these rails LOW at boot and before sleep
// to eliminate phantom battery drain while LoRa/NFC features are inactive.
// Future LoRa/NFC subsystems can replace this call with on-demand power rails.

#if FREEINK_DEVICE_PAPERMONO

#include <M5Ioe1.h>
#include <M5Pm1.h>
#include <PaperMonoBoard.h>

namespace papermono_radios {

inline void powerOffUnusedRadios() {
  using namespace freeink;
  papermono::ensureBooted();

  // M5PM1 GPIO2 -> LoRa_EN (plain push-pull output driven LOW).
  // REG_GPIO_FUNC0 packs 2 bits per GPIO: GPIO2 occupies bits [5:4] (0x30).
  constexpr uint8_t PM1_GPIO2 = 1u << 2;
  constexpr uint8_t PM1_GPIO2_FUNC_MASK = 0x30u;
  m5pm1::updateReg(m5pm1::REG_GPIO_FUNC0, PM1_GPIO2_FUNC_MASK, 0);
  m5pm1::updateReg(m5pm1::REG_GPIO_DRV, PM1_GPIO2, 0);
  m5pm1::updateReg(m5pm1::REG_GPIO_OUT, PM1_GPIO2, 0);
  m5pm1::updateReg(m5pm1::REG_GPIO_MODE, 0, PM1_GPIO2);

  // M5IOE1 radio control pins (bit index = IO number - 1):
  //   IO2  (1 << 1): SX_ANT_SW
  //   IO4  (1 << 3): NFC_EN
  //   IO10 (1 << 9): SX_NRST
  // Leave IO1 (TF_DETECT) and all SDK-managed rails untouched.
  if (m5ioe1::present()) {
    constexpr uint16_t PIN_SX_ANT_SW = 1u << 1;
    constexpr uint16_t PIN_NFC_EN = 1u << 3;
    constexpr uint16_t PIN_SX_NRST = 1u << 9;
    constexpr uint16_t RADIO_MASK = PIN_SX_ANT_SW | PIN_NFC_EN | PIN_SX_NRST;
    m5ioe1::updateReg16(m5ioe1::REG_GPIO_OUT_L, RADIO_MASK, 0);
    m5ioe1::updateReg16(m5ioe1::REG_GPIO_PU_L, RADIO_MASK, 0);
    m5ioe1::updateReg16(m5ioe1::REG_GPIO_PD_L, RADIO_MASK, 0);
    m5ioe1::updateReg16(m5ioe1::REG_GPIO_DRV_L, RADIO_MASK, 0);
    m5ioe1::updateReg16(m5ioe1::REG_GPIO_MODE_L, 0, RADIO_MASK);
  }
}

}  // namespace papermono_radios

#endif  // FREEINK_DEVICE_PAPERMONO
