#include <vector>
#include "FloatyLayer.h"
#include "dao_vc8_intrin.h"

static __forceinline int InitializeVisibility(unsigned char &enabled,
                                              unsigned char &hidden) {
  static_cast<unsigned char volatile &>(enabled) = 1;
  static_cast<unsigned char volatile &>(hidden) = 0;
  return 0;
}

// FUNCTION: 0x0063E400
FloatyLayer::FloatyLayer()
    : stageWidth(InitializeVisibility(pad_0014, hideAllFloaties)),
      stageHeight(0) {}
