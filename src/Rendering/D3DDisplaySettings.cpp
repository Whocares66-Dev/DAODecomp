#include "D3DDriver/D3DDisplaySettings.h"

// From src/Rendering/0x0086BCC0_D3DDriver_D3DDisplaySettings_SetFlags.cpp
// FUNCTION: 0x0086BCC0
void D3DDriver::D3DDisplaySettings::SetFlags(unsigned char r, unsigned char g,
                                             unsigned char b, unsigned char a) {
  flag39 = r;
  flag3A = g;
  flag3B = b;
  flag3C = a;
}
