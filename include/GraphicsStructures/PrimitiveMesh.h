#pragma once
#include "Multithreading/SynchSafePointer.h"

namespace GraphicsStructures
{
class ObjectBlueprint;

// Builds an object blueprint from raw triangle data (0x00557590): positions are
// three floats a vertex, colours one packed ARGB word a vertex.
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl BuildPrimitiveBlueprint(int type, float *positions,
                                                                                  unsigned int *colors, int vertexCount,
                                                                                  unsigned short *indices,
                                                                                  int indexCount);

// The same with every vertex white (0x00558A20).
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreatePrimitiveMesh(int type, float *positions,
                                                                              int vertexCount, unsigned short *indices,
                                                                              int indexCount);
} // namespace GraphicsStructures
