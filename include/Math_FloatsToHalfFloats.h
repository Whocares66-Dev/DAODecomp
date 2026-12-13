#pragma once

// Free functions defined in Math_FloatsToHalfFloats.cpp, declared here once for all users.
namespace GraphicsStructures
{
float *__cdecl ConvertFloat16ToFloat32(float *destination, const unsigned short *source, unsigned int count);
} // namespace GraphicsStructures
