#include <BoardPaperDiy.h>
#include <LgfxEpdConfig.h>
#include <PaperDiyBoard.h>

namespace {

// Before LovyanGFX's Bus_EPD initializes the parallel bus, ensure M5PM1 has
// raised GPIO2 (EPD_PWR) so the e-paper driver circuit is powered. Per-refresh
// boost/output-enable sequencing (OE=45, BST_EN=46, SPV=17) is handled by
// LovyanGFX's stock Bus_EPD::powerControl(), matching M5GFX's board_M5PaperDIY.
bool prepareEpdPower() {
  freeink::paperdiy::ensureBooted();
  return freeink::paperdiy::setEpdPower(true);
}

}  // namespace

namespace freeink {

const LgfxEpdConfig& m5PaperDiyLgfxConfig() {
  static const LgfxEpdConfig cfg = {
      {PAPERDIY_EP_D0, PAPERDIY_EP_D1, PAPERDIY_EP_D2, PAPERDIY_EP_D3, PAPERDIY_EP_D4, PAPERDIY_EP_D5, PAPERDIY_EP_D6,
       PAPERDIY_EP_D7},
      PAPERDIY_EP_SPH,
      PAPERDIY_EP_SPV,
      PAPERDIY_EP_OE,
      PAPERDIY_EP_LE,
      PAPERDIY_EP_CL,
      PAPERDIY_EP_CKV,
      PAPERDIY_EP_PWR,
      16000000,  // busHz — M5GFX bus_speed for board_M5PaperDIY
      8,         // linePadding — M5GFX line_padding for board_M5PaperDIY
      // rotation 0 = SDK native-landscape convention (960x540 framebuffer).
      0,
      {&prepareEpdPower, nullptr, nullptr},
  };
  return cfg;
}

}  // namespace freeink
