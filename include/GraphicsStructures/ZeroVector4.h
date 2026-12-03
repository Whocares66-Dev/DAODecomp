#pragma once
#include "Math/Vector4f.h"

namespace GraphicsStructures
{
// The four-zero vector, built once (0x00C31BB0, guard 0x00C31BC0). The out-of-line copy is 0x0055F340
// (ObjectNodePointLightBlueprint.cpp emits it); ObjectNodeLightProbeBlueprint::ClearIrradiance and the
// XMLToGff4Converter joint readers inline it.
inline const Math::Vector4f *__cdecl GetZeroVector4()
{
    static Math::Vector4f s_zero(0.0f, 0.0f, 0.0f, 0.0f);
    return &s_zero;
}
} // namespace GraphicsStructures
