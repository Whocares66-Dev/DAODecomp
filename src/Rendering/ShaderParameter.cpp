#include "Renderer/ShaderParameter.h"

// FUNCTION: 0x005279D0
Renderer::ShaderParameter::ShaderParameter(ECBase::ECString n, int a7, int a8,
                                           int a9, int a10, int a11, int a12,
                                           int a13, unsigned char a14, int a15)
    : name(n) {
  unk1C = a9;
  unk20 = a10;
  unk24 = a11;
  unk28 = a12;
  unk2C = a7;
  unk30 = a8;
  unk34 = a13;
  unk38 = a14;
  unk3C = a15;
}
