#include "dao_vc8_intrin.h"
#include <intrin.h>
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <NxConvexShapeDesc.h>
#include <NxTriangleMeshShapeDesc.h>
#include "Physics/ConvexShapePrototype.h"
#include "Physics/MeshShapePrototype.h"
#include "GraphicsStructures/XMLToGff4Converter.h"
#include "GraphicsStructures/StreamData.h"
#include "GraphicsStructures/Array.h"
#include "XML_Document_Node.h"
#include "XMLParser3000/ExpatParser.h"
#include "Gff4/Template.h"
#include "Gff4/TemplateView.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "WideStringStream.h"
#include "Gff4/FlatRef.h"
#include "Physics/MemoryStream.h"
#include "Physics/ClothMeshPrototype.h"
#include "Physics/PhysicsManager.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/VertexElement.h"
#include <new>
#include <stdlib.h>
#include "Gff4/FlatFile.h"
#include <string.h>
#pragma intrinsic(_ReadWriteBarrier)

extern ECBase::ECString g_emptyString;
extern float g_jointLimitInfinity;

// These vector members are called out of line in the executable.
template __declspec(noinline) unsigned int &std::vector<unsigned int>::back();

// FUNCTION: 0x0057A550
GraphicsStructures::XMLToGff4Converter::~XMLToGff4Converter()
{
}

// Points a prototype at the parsed vertex (xyz floats) and triangle (3 indices) lists for cooking.

// Keep the StreamData vector's push_back out of line as in the executable.
#pragma inline_depth(1)

#pragma inline_depth()

// ---- from g5.cpp

namespace Math
{
float __cdecl SphereVolume(float radius);
float __cdecl BoxVolume(float *extents);
float __cdecl CapsuleVolume(float length, float radius);
} // namespace Math

namespace GraphicsStructures
{
// 0x00599C40: the vector's first element, or null when it is empty; out of line
// with the vector in ecx.
template <class T> T *__fastcall VectorFrontOrNull(ECBase::ECDynArray<T> *v);
} // namespace GraphicsStructures

template __declspec(noinline) std::vector<long>::vector(unsigned int);

// The original unit sees this body (noinline, still called out of line); it
// changes how the callers' stack slots are shared.
__declspec(noinline) inline void Gff4::FlatRef::SetByteField(void *field, const unsigned char *value)
{
    if (field)
        *(unsigned char *)GetFieldPtr(field) = *value;
}

#pragma intrinsic(_ReadWriteBarrier)

// The attribute name and default are by-reference temporaries of a derived string.

// ---- from wrap.cpp

// ---- mesh-shape and stream readers

// The spawn-volume stream calls these ECDynArray accessors out of line.
template __declspec(noinline) float *ECBase::ECDynArray<float>::Begin();
template __declspec(noinline) float *ECBase::ECDynArray<float>::End();
template <> GraphicsStructures::Array<Math::Vector4f>::~Array() throw();

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements); // 0x0053AFF0
}
