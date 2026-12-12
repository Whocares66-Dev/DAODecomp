#pragma once
#include "Math/Matrix4x4f.h"
#include "Math/Vector4f.h"

namespace Renderer
{
namespace ShadowMaps
{
// Graphics::ProvideBufferParameter supplies 0x90 bytes for usage 0x19.
// StopPartition (0x00452D40) writes the depth span into the far matrix's m33.
struct ShaderBuffer
{
    Math::Matrix4x4f nearTextureMatrix; // +0x00
    Math::Matrix4x4f farTextureMatrix;  // +0x40
    Math::Vector4f nearEndPlane;        // +0x80, xyz normal and w distance
};
extern ShaderBuffer s_shaderBuffer;
} // namespace ShadowMaps
} // namespace Renderer
