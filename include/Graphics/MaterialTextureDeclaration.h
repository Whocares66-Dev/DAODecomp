#pragma once
#include "ECBase/ECString.h"

namespace Graphics
{
class MaterialTextureDeclaration
{
  public:
    // Default ctor (folded with 0x004F26B0), copy ctor (0x004FEA00), and dtor
    // (folded with 0x00491460) are compiler-generated inline.
    int parameterNameId;        // +0x00
    ECBase::ECString prefix;    // +0x04
    ECBase::ECString suffix;    // +0x20
    unsigned int defaultNameId; // +0x3C
};
} // namespace Graphics
