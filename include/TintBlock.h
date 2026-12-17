#pragma once
// TintBlock: a named set of ten tint colours (0xBC bytes). CAppearance holds
// one at +0x6C; a std::vector<TintBlock> divides by 0xBC (0x0069FB10).
// Constructor 0x00748280 fills the two opacities from Zero() and the eight
// channel colours with (1,1,1,1).
#include "Math/VectorUA4f.h"
#include "ECBase/ECString.h"
#include <stddef.h>

// The colours are separate members, named after the tint file's fields (CAppearance::LoadTint 0x00749600): the
// implicit copy constructor 0x0069EC70 and assignment 0x0069F6A0 copy the name and then each colour in turn with
// the vector's out-of-line copy (0x00933D70).
class TintBlock
{
  public:
    TintBlock(); // 0x00748280

    ECBase::ECString name;            // +0x0
    Math::VectorUA4f diffuseOpacity;  // +0x1C, TintMaskDiffuseOpacity
    Math::VectorUA4f specularOpacity; // +0x2C, TintMaskSpecularOpacity
    Math::VectorUA4f diffuseA;        // +0x3C, TintMaskDiffuseA
    Math::VectorUA4f diffuseR;        // +0x4C, TintMaskDiffuseR
    Math::VectorUA4f diffuseG;        // +0x5C, TintMaskDiffuseG
    Math::VectorUA4f diffuseB;        // +0x6C, TintMaskDiffuseB
    Math::VectorUA4f specularA;       // +0x7C, TintMaskSpecularA
    Math::VectorUA4f specularR;       // +0x8C, TintMaskSpecularR
    Math::VectorUA4f specularG;       // +0x9C, TintMaskSpecularG
    Math::VectorUA4f specularB;       // +0xAC, TintMaskSpecularB
};
