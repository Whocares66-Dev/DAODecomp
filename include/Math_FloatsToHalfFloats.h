#pragma once

// Free functions defined in Math_FloatsToHalfFloats.cpp, declared here once for all users.
namespace Math
{
unsigned short * FloatsToHalfFloats(unsigned short *, const float *, unsigned int);
} // namespace Math

namespace GraphicsStructures
{
float * ConvertFloat16ToFloat32(float *, unsigned short *, unsigned int);
} // namespace GraphicsStructures
