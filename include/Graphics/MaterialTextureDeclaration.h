#pragma once
#include "ECBase/ECString.h"

namespace Graphics
{
class MaterialTextureDeclaration
{
  public:
    MaterialTextureDeclaration();                                         // 0x004F26B0
    MaterialTextureDeclaration(const MaterialTextureDeclaration &source); // 0x004FEA00
    ~MaterialTextureDeclaration();                                        // 0x00491460
    int parameterNameId;                                                  // +0x00
    ECBase::ECString prefix;                                              // +0x04
    ECBase::ECString suffix;                                              // +0x20
    unsigned int defaultNameId;                                           // +0x3C
};
} // namespace Graphics
