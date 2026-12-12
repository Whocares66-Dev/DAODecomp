#pragma once
#include "Multithreading/SynchSafePointer.h"

namespace GraphicsStructures
{
class ObjectBlueprint;

// Builds an object blueprint from vertex positions and packed color words.
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl BuildPrimitiveBlueprint(int type, const float *positions,
                                                                                  const unsigned int *colors,
                                                                                  int vertexCount,
                                                                                  unsigned short *indices,
                                                                                  int indexCount); // 0x00557590

// The same with every vertex white (0x00558A20).
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreatePrimitiveMesh(int type, float *positions,
                                                                              int vertexCount, unsigned short *indices,
                                                                              int indexCount);
} // namespace GraphicsStructures
