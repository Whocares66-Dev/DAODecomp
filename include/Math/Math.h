#pragma once

namespace Math
{
float __cdecl FastSin(float x);                                 // 0x004CB3E0
float __cdecl ReciprocalNR(float x);                            // 0x004CB490
float __cdecl HomogeneousLength(float *v);                      // 0x004EAD30
int __cdecl IsWithinTolerance(float a, float b, float tol);     // 0x004EDDE0
float __cdecl SineEaseLookup(float t);                          // 0x004EDF40
float __cdecl FastSqrt(float x);                                // 0x0052CFF0
float __stdcall Lerp(float fraction, float from, float to);     // 0x0063BF60
float __stdcall InverseLerp(float value, float from, float to); // 0x0063BF80
float __cdecl Clamp(float value, float maximum, float minimum); // 0x0079C2D0
unsigned short *__cdecl FloatsToHalfFloats(unsigned short *dest, const float *source,
                                           unsigned int count); // 0x00A28440
float __cdecl SphereVolume(float radius);                       // 0x00A2C4F0
float __cdecl BoxVolume(float *extents);                        // 0x00A2C510
float __cdecl CapsuleVolume(float length, float radius);        // 0x00A2C530
} // namespace Math

// Free functions defined in Math.cpp, declared here once for all users.
namespace Math
{
float SineEaseLookup(float);
} // namespace Math
