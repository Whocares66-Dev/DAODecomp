#pragma once

// OC3Ent FaceFX 1.x platform constants (FxPlatform.h).
// FxInvalidValue (-2^31 = 0xCF000000) is emitted into non-COMDAT .rdata in
// every TU that includes a FaceFX header referencing it (21 TUs in GOG:
// 20 FaceFX TUs at 0x00B57268..0x00B57BE8 + FacialAnimationManager.cpp 0x00B2B4DC).
namespace OC3Ent
{
namespace Face
{
static const float FxInvalidValue = -2147483648.0f;
} // namespace Face
} // namespace OC3Ent
