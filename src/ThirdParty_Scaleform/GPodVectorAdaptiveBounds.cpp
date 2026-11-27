// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GContainers.h"
#include "gfx/GFxMesh.h"

// FUNCTION: 0x00946E50 GPodVectorAdaptiveBounds<GFxMeshSet*>::operator[]
template GFxMeshSet *&GPodVectorAdaptiveBounds<GFxMeshSet *>::operator[](int);
