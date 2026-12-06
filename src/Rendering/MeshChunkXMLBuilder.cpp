// The original translation unit of the object 0x0057F610..0x00586270 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define XMLBUILDER_OUT_OF_LINE
#include "GraphicsStructures/MeshChunkXMLBuilder.h"
#include "GraphicsStructures/MeshXMLBuilder.h"
#include "Gff4/FlatFile.h"
#include "Gff4/TemplateView.h"
#include <stdlib.h>
#include <wchar.h>
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "Graphics/GraphicsDriver.h"
#pragma hdrstop

static __forceinline void SetOffsetById(Gff4::FlatRef &r, Gff4::TemplateView &tv, unsigned int id, unsigned int val)
{
    r.SetOffsetField(r.GetTemplateView(&tv)->FindFieldById(id), val);
}

static __forceinline void SetByteById(Gff4::FlatRef &r, Gff4::TemplateView &tv, unsigned int id, unsigned char val)
{
    r.SetByteField(r.GetTemplateView(&tv)->FindFieldById(id), &val);
}

#include "Gff4/FlatListRef.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"

extern "C" int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

namespace GraphicsStructures
{
class StreamSubObject
{
  public:
    virtual void vf0();
    virtual void vf4(void *attrs);
};

} // namespace GraphicsStructures

extern "C" int __cdecl wprintf(const wchar_t *format, ...);

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Gff4
{
struct VertexDeclarationViews
{
    Gff4::TemplateView method;
    Gff4::TemplateView element;
    Gff4::TemplateView usage;
    Gff4::TemplateView offset;
    Gff4::TemplateView usageIndex;
    Gff4::TemplateView type;
    Gff4::TemplateView stream;
};

inline unsigned int FlatListRef::GetCount()
{
    if (offset == -1)
        return 0;
    const unsigned char *base;
    FlatFile *f = file;
    unsigned char *first = ((unsigned char **)&f->data)[1];
    if (first != 0)
    {
        unsigned char *last = ((unsigned char **)&f->data)[2];
        unsigned char **end = &((unsigned char **)&f->data)[2];
        if (last - first != 0)
        {
            if (!(first <= last))
                _invalid_parameter_noinfo();
            if (!(first < *end))
                _invalid_parameter_noinfo();
            base = first;
        }
        else
        {
            base = 0;
        }
    }
    else
    {
        base = 0;
    }
    return *(unsigned int *)(base + offset);
}

} // namespace Gff4

extern int g_meshVertexDeclaratorTemplate;

namespace GraphicsStructures
{
__forceinline unsigned int AllocStructList(Gff4::FlatFile *file, unsigned int templateIndex, unsigned int count)
{
    return file->AllocStructArray(templateIndex, count, 0);
}

__forceinline void WriteVertexDeclaratorElement(const VertexDeclarator &e, Gff4::FlatRef &ref, unsigned int &value,
                                                Gff4::VertexDeclarationViews &views)
{
    ref.SetDwordField(ref.GetTemplateView(&views.stream)->FindFieldById(0x1f5a), &e.stream);
    ref.SetDwordField(ref.GetTemplateView(&views.offset)->FindFieldById(0x1f5b), &e.offset);
    value = e.type;
    ref.SetDwordField(ref.GetTemplateView(&views.type)->FindFieldById(0x1f5c), &value);
    value = e.usage;
    ref.SetDwordField(ref.GetTemplateView(&views.usage)->FindFieldById(0x1f5d), &value);
    ref.SetDwordField(ref.GetTemplateView(&views.usageIndex)->FindFieldById(0x1f5e), &e.usageIndex);
    ref.SetDwordField(ref.GetTemplateView(&views.method)->FindFieldById(0x1f5f), &e.method);
}

} // namespace GraphicsStructures

void _invalid_parameter_noinfo();

typedef stdext::hash_map<ECBase::ECString, ECBase::ECString, ECBase::ECHashParams<ECBase::ECString> > XMLAttributeMap;

// and its lower_bound 0x00A28B50 (a member of the hash table base)
typedef XMLAttributeMap::_Mybase XMLAttributeHash;

namespace GraphicsStructures
{
typedef XMLAttributeMap AttributeMap;

// a key test as the attribute readers write it: the map's emptiness, then its
// end, then lower_bound 0x00A28B50
__forceinline bool HasAttribute(AttributeMap &map, const ECBase::ECString &key)
{
    if (map.empty())
        return false;
    AttributeMap::iterator end = map.end();
    AttributeMap::iterator it = map.lower_bound(key);
    if (it != end)
        return true;
    return false;
}

} // namespace GraphicsStructures

__forceinline void WriteDwordField(Gff4::FlatRef *fr, unsigned int id, const unsigned int *v)
{
    Gff4::TemplateView out;
    fr->SetDwordField(fr->GetTemplateView(&out)->FindFieldById(id), v);
}

namespace
{
// Preserve the by-value argument construction used by the attribute-map ABI.

}

#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <xmmintrin.h>
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Physics/ShapePrototype.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/PhysicsManager.h"
#include "Physics/MeshShapePrototype.h"
#include "Physics/MemoryStream.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/Object.h"
#include "D3DDriver/D3DBatch.h"
#include "Renderer/FrameBufferEffects.h"
#include <malloc.h>
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/PrimitiveMesh.h"
#include <dao_x87.h>
#include "Graphics/MaterialObjectManager.h"
#include <new>
#include <math.h>
#include "GraphicsStructures/ObjectNodeMeshBlueprint.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "GraphicsStructures/LoadMorph.h"
#include "Graphics/IBaseObject.h"
#include "GraphicsStructures/LightmapRecord.h"
#include "GraphicsStructures/MorphBuilderXML.h"
#include "XMLParser3000/ExpatParser.h"
#include "Resources.h"
#include "ECResMan.h"

extern int g_primitiveSegments;

extern Graphics::GraphicsDriver *g_primitiveGraphicsDriver;

extern bool g_primitiveMaterialNoD;

extern bool g_primitiveMaterialW;

inline void *operator new(size_t, Math::VectorUA4f *destination) throw()
{
    return destination;
}

extern Math::VectorUA4f g_primitiveColor;

extern Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveBoxMesh;

extern Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveConeMesh;

extern Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveCylinderMesh;

extern Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveCapsuleMesh;

extern Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> g_primitiveSphereMesh;

extern Graphics::RenderStream *g_primitiveSphereVertexBuffer;

extern Graphics::RenderStream *g_primitiveBoxVertexBuffer;

extern Graphics::RenderStream *g_primitiveSphereIndexBuffer;

extern Graphics::RenderStream *g_primitiveBoxIndexBuffer;

extern int g_primitiveDebugScene;

extern bool g_primitiveMaterialText;

extern float g_primitiveAlpha;

namespace GraphicsStructures
{
void __cdecl SetNodeTreeMaterialName(ObjectNodeBlueprint *, const ECBase::ECString &);

void __cdecl AddNodeTreeRenderFlags(ObjectNode *, unsigned int);

void __cdecl SetColor(Graphics::IBaseObject *, void *);

void __cdecl SetPrimitiveMaterial(Graphics::IBaseObject *, bool, bool);

Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateBoxMesh();

Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateConeMesh();

Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateCylinderMesh();

Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateCapsuleMesh();

Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl CreateSphereMesh();

__declspec(noalias) void __cdecl BuildSphereMesh(const Math::Vector4f *, float, int, float **, int *, unsigned short **,
                                                 int *);

extern unsigned short s_frameStamp; // 0x00BF8510 (a word: UpdateBonePalette 0x0055B180 reads it with movzx)

} // namespace GraphicsStructures

namespace Physics
{
class RigidBodyPrototype;

RigidBodyPrototype *__cdecl MakeBoxBodyPrototype(const Vector3f *shapeArg, const Vector3f *position,
                                                 const Math::VectorUA4f *rotation);

} // namespace Physics

// Round each scaled coordinate to float before passing it to the physics
// prototype.
static __forceinline Vector3f HalfOf(__m128 v)
{
    float *p = (float *)&v;
    float a = p[0] * 0.5;
    float b = p[1] * 0.5;
    float c = p[2] * 0.5;
    Vector3f r;
    r.x = a;
    r.y = b;
    r.z = c;
    return r;
}

static __forceinline void __fastcall SetShapeOwner(Physics::ShapePrototype *shape, int owner)
{
    shape->collisionMask = owner;
}

struct ShapeRange
{
    Physics::ShapePrototype **first;
    Physics::ShapePrototype **last;
};

static __forceinline ShapeRange GetShapes(ECBase::ECDynArray<Physics::ShapePrototype *> *shapes)
{
    Physics::ShapePrototype **first;
    Physics::ShapePrototype **last;
    shapes->GetRange(&first, &last);
    ShapeRange result = {first, last};
    return result;
}

namespace GraphicsStructures
{
extern int s_primitiveTopologies[7];

extern float s_primitivePointSize;

} // namespace GraphicsStructures

// the vector's first element or 0, with the checked iterator's tests inline
// (the exe's code)
template <class V> __forceinline typename V::value_type *PrimitiveData(V *v)
{
    if (v->size() > 0)
        return &*v->begin();
    return 0;
}

template __declspec(noinline) void std::vector<unsigned>::resize(unsigned);

namespace GraphicsStructures
{
void __cdecl BuildCircleVertices(const float *, float, int, float *);

}

#include "Gff4/FlatRef.h"
#include "Gff4/Field.h"

void __cdecl _invalid_parameter_noinfo();

struct FlatRefLocal
{
    int v[4];
};

#include "GraphicsStructures/XMLBuilder.h"
#include "Animation/AnimationTreeBuilder.h"
#include <string.h>

template __declspec(noinline) void std::vector<Animation::AnimationTreeBuilder::Node>::resize(
    unsigned int, Animation::AnimationTreeBuilder::Node);

template __declspec(noinline) std::vector<Animation::AnimationTreeBuilder::Node>::~vector();

template __declspec(noinline) void std::vector<unsigned int>::resize(unsigned int);

// NodeVector::PushBack inlines the VC8 implementation.
template __forceinline void std::vector<Animation::AnimationTreeBuilder::Node>::push_back(
    const Animation::AnimationTreeBuilder::Node &);

namespace Animation
{

}

#include "GraphicsStructures/MeshBuilderXML2.h"
#include "Gff4/Template.h"
#include "ECBase/ECDynArrayOps.h"

static int s_additionalStreamTemplate;

int g_meshChunkTemplate;

template __declspec(noinline) std::vector<void *>::~vector();

int g_meshChunkBoundsTemplate;

int g_meshVertexDeclaratorTemplate;

static __forceinline void AddMeshField(Gff4::Template &definition, unsigned int id, unsigned int type)
{
    definition.AddField(id, Gff4::FieldType(type));
}

#include "Gff4/TypeWord.h"
#include <algorithm>

namespace Gff4
{
static __forceinline void InitializeField(Field &field, unsigned int id, unsigned int type, unsigned int offset)
{
    memset(&field, 0, sizeof(field));
    field.label = id;
    field.typeWord = type;
    field.offset = offset;
}

} // namespace Gff4

static __forceinline void InitializeField(Gff4::Field &field, unsigned int id, unsigned int type, unsigned int offset)
{
    memset(&field, 0, sizeof(field));
    field.label = id;
    field.typeWord = type;
    field.offset = offset;
}

namespace Gff4
{
static __forceinline int AddUniqueTemplate(ECBase::ECDynArray<Template> &templates, const Template &sorted)
{
    int idx = templates.IndexOf(sorted);
    if (idx == -1)
    {
        idx = templates.size();
        templates.push_back(sorted);
    }
    return idx;
}

} // namespace Gff4

#include <ctype.h>
#include <stdio.h>
#include "WideStringStream.h"
#include <hash_map>

template <> std::wistream &std::wistream::get(wchar_t &ch);

namespace Math
{
unsigned short *__cdecl FloatsToHalfFloats(unsigned short *, const float *, unsigned int);

}

typedef stdext::hash_map<ECBase::ECString, ECBase::ECString, ECBase::ECHashParams<ECBase::ECString> > StreamAttrMap;

namespace GraphicsStructures
{
int __cdecl ParseFloatList(const wchar_t *text, float *out, int stride);

int __cdecl ParseVertexElement(const wchar_t *text, int declType, unsigned char *out);

int __cdecl ParseIndexList(const wchar_t *text, int indexType, void *out);

} // namespace GraphicsStructures

namespace D3DDriver
{
unsigned int __cdecl GetVertexElementTypeSize(int type);

}

namespace ECBase
{
static __forceinline bool operator!=(ECString &a, const ECString &b)
{
    return a.operator!=(const_cast<ECString *>(&b));
}

} // namespace ECBase

static __forceinline bool StreamStringEqualWide(ECBase::ECString &a, const wchar_t *b)
{
    return a.operator==(b);
}

static __forceinline bool StreamStringNotEqualWide(ECBase::ECString &a, const wchar_t *b)
{
    return a.operator!=(b);
}

static __forceinline bool StreamAttrFound(StreamAttrMap &m, const ECBase::ECString &k)
{
    StreamAttrMap::iterator e = m.end();
    StreamAttrMap::iterator i = m.lower_bound(k);
    return i != e;
}

static __forceinline bool StreamAttrContains(StreamAttrMap &m, const ECBase::ECString &k)
{
    return !m.empty() && StreamAttrFound(m, k);
}

namespace GraphicsStructures
{
__forceinline const XMLBuilder &InitializeXMLBuilder(XMLBuilder *builder)
{
    builder->builderKind = 4;
    return *builder;
}

} // namespace GraphicsStructures

#include "GraphicsStructures/VertexElement.h"
#include "Math/Sphere.h"
#include "Math/AABB.h"

namespace GraphicsStructures
{
VertexElement *__cdecl GroupVertexElementsByStream(VertexElement *elements, unsigned int count);

float *__cdecl ConvertFloat16ToFloat32(float *out, unsigned short *in, unsigned int count);

} // namespace GraphicsStructures

// The extra-stream arrays use the out-of-line vector cleanup in this unit.

__forceinline Math::Sphere::Sphere(const void *point, const void *r) : center()
{
    const float *xyz = static_cast<const float *>(point);
    center.x = xyz[0];
    center.y = xyz[1];
    center.z = xyz[2];
    radius = *static_cast<const float *>(r);
}

typedef std::vector<GraphicsStructures::StreamDataXMLBuilder *>::iterator StreamIterator;

static __forceinline GraphicsStructures::StreamDataXMLBuilder *StreamAt(const StreamIterator &it)
{
    return *it;
}

// FUNCTION: 0x0057F610
void GraphicsStructures::MeshXMLBuilder::SetName(const wchar_t *n)
{
    name.Assign(n);
}

// FUNCTION: 0x0057F620
void GraphicsStructures::MeshXMLBuilder::SetVersion(int value)
{
    version = value;
}

// FUNCTION: 0x0057F630
void GraphicsStructures::MeshChunkXMLBuilder::SetName(const ECBase::ECString &name)
{
    this->name = name;
}

// From
// src/Rendering/0x0057F640_GraphicsStructures_MeshChunkXMLBuilder_TakeMeshChunk.cpp
// FUNCTION: 0x0057F640
GraphicsStructures::MeshChunk *GraphicsStructures::MeshChunkXMLBuilder::TakeMeshChunk()
{
    MeshChunk *result = meshChunk;
    meshChunk = 0;
    return result;
}

// From
// src/Rendering/0x0057F650_GraphicsStructures_MeshChunkXMLBuilder_LogOptimization.cpp
// FUNCTION: 0x0057F650
bool GraphicsStructures::MeshChunkXMLBuilder::LogOptimization()
{
    int mode = optimizationMode;
    if (mode == 0)
    {
        wprintf(L"No mesh optimization performed.\n");
        return true;
    }
    if (mode == 1)
    {
        wprintf(L"Performing index-buffer optimization.\n");
        return true;
    }
    if (mode == 2)
    {
        wprintf(L"Performing vertex- and index-buffer optimization.\n");
    }
    return true;
}

// Internal helper called only from
// GraphicsStructures::MeshChunkXMLBuilder::Finish (0x00581BE0), which has
// 16-byte-aligned stack locals (so VC8 keeps ebx for stack alignment and passes
// count on the stack).

namespace GraphicsStructures
{
// From src/Rendering/0x0057F6A0_GraphicsStructures_FindIndexRange32.cpp
// FUNCTION: 0x0057F6A0
static void FindIndexRange32(const unsigned int *indices, unsigned int count, unsigned int &minIndex,
                             unsigned int &maxIndex)
{
    for (unsigned int i = 0; i < count; ++i)
    {
        if (indices[i] < minIndex)
        {
            minIndex = indices[i];
        }
        if (indices[i] > maxIndex)
        {
            maxIndex = indices[i];
        }
    }
}

// From src/Rendering/0x0057F6D0_GraphicsStructures_FindIndexRange16.cpp
// FUNCTION: 0x0057F6D0
static void FindIndexRange16(const unsigned short *indices, unsigned int count, unsigned int &minIndex,
                             unsigned int &maxIndex)
{
    for (unsigned int i = 0; i < count; ++i)
    {
        if (indices[i] < minIndex)
        {
            minIndex = indices[i];
        }
        if (indices[i] > maxIndex)
        {
            maxIndex = indices[i];
        }
    }
}

} // namespace GraphicsStructures

template __declspec(noinline) bool std::vector<GraphicsStructures::LightmapRecord>::empty() const;

extern ECBase::ECString DAT_00C31D8C;

extern ECBase::ECString g_xmlExtension;

extern ECBase::ECString g_emptyString;

extern const unsigned int DAT_00AF046C;

__forceinline Resources::~Resources()
{
    Release();
}

static __forceinline bool MorphParseSucceeded(bool value)
{
    return value != __noop();
}

namespace GraphicsStructures
{
Multithreading::SynchSafePointer<Morph> LoadMorph(ECBase::ECString *name, Graphics::GraphicsDriver *device);

}

// From src/Resources/0x0057F700_Gff4_FlatRef_SetByteField.cpp
// FUNCTION: 0x0057F700
inline __declspec(noinline) void Gff4::FlatRef::SetByteField(void *fieldRef, const unsigned char *value)
{
    if (fieldRef != 0)
    {
        unsigned char *p = (unsigned char *)GetFieldPtr(fieldRef);
        *p = *value;
    }
}

// From src/Resources/0x0057F720_Gff4_FlatRef_SetVector4Field.cpp
// FUNCTION: 0x0057F720
void Gff4::FlatRef::SetVector4Field(FieldRef *fieldRef, const float *value)
{
    if (fieldRef != 0)
    {
        float *p = (float *)GetFieldPtr(fieldRef);
        if (p != value)
        {
            unsigned int *d = (unsigned int *)p;
            const unsigned int *s = (const unsigned int *)value;
            d[0] = s[0];
            d[1] = s[1];
            d[2] = s[2];
            d[3] = s[3];
        }
    }
}

// From src/Rendering/0x0057F750_GraphicsStructures_XMLBuilder_XMLBuilder.cpp
// FUNCTION: 0x0057F750
inline GraphicsStructures::XMLBuilder::~XMLBuilder()
{
}

// Keep an emitted copy for the annotated owner and its vftable check.
#pragma optimize("", off)

#pragma optimize("", on)

// FUNCTION: 0x0057F780
void GraphicsStructures::MeshXMLBuilder::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do
    {
        if (_wcsicmp(attributes[i], L"Name") == 0)
            SetName(attributes[i + 1]);
        else if (_wcsicmp(attributes[i], L"Version") == 0)
            SetVersion(_wtoi(attributes[i + 1]));
        i += 2;
    } while (attributes[i] != 0);
}

// From
// src/Rendering/0x0057F7F0_GraphicsStructures_MeshChunkXMLBuilder_ReadAttributes.cpp
// FUNCTION: 0x0057F7F0
void GraphicsStructures::MeshChunkXMLBuilder::ReadAttributes(const wchar_t **attributes)
{
    for (int i = 0; attributes[i] != 0; i += 2)
    {
        const wchar_t **p = attributes + i;
        if (_wcsicmp(p[0], L"Name") == 0)
        {
            SetName(p[1]);
        }
        else if (_wcsicmp(p[0], L"optimize") == 0)
        {
            if (_wcsicmp(p[1], L"Indices") == 0)
            {
                optimizationMode = 1;
            }
            else if (_wcsicmp(p[1], L"All") == 0)
            {
                optimizationMode = 2;
            }
            else
            {
                _wcsicmp(p[1], L"None");
                optimizationMode = 0;
            }
        }
    }
}

// From
// src/Rendering/0x0057F910_GraphicsStructures_MeshChunkXMLBuilder_EndChildElement.cpp
// FUNCTION: 0x0057F910
bool GraphicsStructures::MeshChunkXMLBuilder::EndChildElement(const wchar_t *name, void *child, bool *done)
{
    if (_wcsicmp(name, L"Data") == 0)
    {
        StreamDataXMLBuilder *streamBuilder =
            static_cast<StreamDataXMLBuilder *>(static_cast<XMLParser3000::XMLNodeBuilder *>(child));
        if (!streamBuilder->isEmpty)
        {
            MeshChunkXMLBuilder *self = this;
            self->AddStream(streamBuilder);
            *done = false;
        }
        else
        {
            *done = true;
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x0057F970 XMLParser2::IBuilder::~IBuilder

// From src/Resources/0x0057F9B0_Gff4_FlatRef_GetFieldRefById.cpp
// FUNCTION: 0x0057F9B0
void *Gff4::FlatRef::GetFieldRefById(void *out, unsigned int key)
{
    Gff4::TemplateView local;
    Field *field = static_cast<TemplateView *>(GetTemplateView(&local))->FindFieldById(key);
    if (field != 0)
    {
        ((FlatRef *)out)->Set(file, static_cast<unsigned short>(field->typeWord), field->offset + dataOffset);
        return out;
    }
    ((FlatRef *)out)->Set(file, 0, 0);
    return out;
}

// From
// src/Rendering/0x0057FA10_GraphicsStructures_MeshChunkXMLBuilder_WriteBounds.cpp
// FUNCTION: 0x0057FA10
void GraphicsStructures::MeshChunkXMLBuilder::WriteBounds(const float *boxMin, const float *boxMax, const float *sphere)
{
    int local1c[3];
    Gff4::TemplateView local10;
    Gff4::FlatRef *ref = (Gff4::FlatRef *)local1c;

    flatRef.GetFieldRefById(local1c, 0x1f54);

    ref->SetVector4Field((Gff4::FieldRef *)ref->GetTemplateView(&local10)->FindFieldById(0x1f51), boxMin);
    ref->SetVector4Field((Gff4::FieldRef *)ref->GetTemplateView(&local10)->FindFieldById(0x1f52), boxMax);
    ref->SetVector4Field((Gff4::FieldRef *)ref->GetTemplateView(&local10)->FindFieldById(0x1f53), sphere);
}

// From
// src/Rendering/0x0057FAB0_GraphicsStructures_MeshChunkXMLBuilder_MeshChunkXMLBuilder.cpp
// FUNCTION: 0x0057FAB0
GraphicsStructures::MeshChunkXMLBuilder::~MeshChunkXMLBuilder()
{
    delete meshChunk;
    for (std::vector<StreamDataXMLBuilder *>::const_iterator it = streams.ids.begin(); it != streams.ids.end(); ++it)
    {
        delete *it;
    }
    delete buf58;
    delete buf5c;
}

// From
// src/Rendering/0x0057FBE0_GraphicsStructures_MeshChunkXMLBuilder_WriteVertexDeclarators.cpp
// FUNCTION: 0x0057FBE0
void GraphicsStructures::MeshChunkXMLBuilder::WriteVertexDeclarators(const VertexDeclarator *declarators,
                                                                     unsigned int count)
{
    Gff4::VertexDeclarationViews views;
    struct
    {
        Gff4::FlatListRef list;
        unsigned int offset;
    } output;
    output.offset = AllocStructList(flatRef.file, g_meshVertexDeclaratorTemplate, count);
    flatRef.file->GetOffsetFirstRefAt(static_cast<void *>(&output.list), output.offset);
    for (unsigned int i = 0; i < output.list.GetCount(); ++i)
    {
        struct
        {
            unsigned int value;
            Gff4::FlatRef ref;
        } work;
        output.list.GetElement(work.ref, i, views.element);
        WriteVertexDeclaratorElement(declarators[i], work.ref, work.value, views);
    }
    flatRef.SetOffsetField(flatRef.GetTemplateView(&views.method)->FindFieldById(0x1f59), output.offset);
}

// FUNCTION: 0x0057FE60
void GraphicsStructures::MeshBuilderXML2::CharacterData(const wchar_t *text, int length)
{
    if (!field2C)
    {
        if ((field1C.Back())->builderKind == 4)
        {
            StreamDataXMLBuilder *b = static_cast<StreamDataXMLBuilder *>(field1C.Back());
            int need = b->textLength + length;
            if (b->textCapacity <= (unsigned int)need + 1)
            {
                unsigned int cap = (unsigned int)need * 2 + 2;
                if (cap < 0x1000)
                {
                    cap = 0x1000;
                }
                wchar_t *dst = new wchar_t[cap];
                memset(dst, 0, cap * 2);
                b->textCapacity = cap;
                if (b->text != 0)
                {
                    memcpy(dst, b->text, b->textLength * 2);
                    delete[] b->text;
                }
                b->text = dst;
            }
            memcpy(b->text + b->textLength, text, length * 2);
            b->textLength = b->textLength + length;
            b->text[b->textLength] = 0;
        }
    }
}

// FUNCTION: 0x0057FF30
GraphicsStructures::MeshXMLBuilder::~MeshXMLBuilder()
{
    for (std::vector<MeshChunkXMLBuilder *>::const_iterator it = chunks.begin(); it != chunks.end(); ++it)
        delete *it;
}

// From
// src/Rendering/0x005800F0_GraphicsStructures_MeshChunkXMLBuilder_MeshChunkXMLBuilder.cpp
// FUNCTION: 0x005800F0
GraphicsStructures::MeshChunkXMLBuilder::MeshChunkXMLBuilder(MeshChunk *meshChunk_, Gff4::FlatRef flatRef_, int a5,
                                                             int a, int b, int c)
    : XMLBuilder(2), meshChunk(meshChunk_), a5Field(a5)
{
    s3.a = a;
    s3.b = b;
    s3.c = c;
    // The reference occupies +0x78..+0x83; its offset was formerly a separate a4.
    flatRef.file = flatRef_.file;
    // Preserve the executable's ordered file/index stores without making every
    // index read volatile.
    *(volatile unsigned int *)&flatRef.index = flatRef_.index;
    indexCount = 0;
    vertexCount = 0;
    buf58 = 0;
    buf5c = 0;
    optimizationMode = 0;
    buildFailed = false;
    flatRef.dataOffset = flatRef_.dataOffset;
    allVertexStreamsInstanced = false;
}

// FUNCTION: 0x00580240
void GraphicsStructures::MeshXMLBuilder::AddChunk(MeshChunkXMLBuilder *chunkBuilder)
{
    chunks.push_back(chunkBuilder);
}

// From
// src/Rendering/0x00580250_GraphicsStructures_MeshChunkXMLBuilder_AddStream.cpp
// FUNCTION: 0x00580250
void GraphicsStructures::MeshChunkXMLBuilder::AddStream(StreamDataXMLBuilder *streamBuilder)
{
    streams.ids.push_back(streamBuilder);
}

// From src/Resources/0x00580260_Gff4_FlatFile_AppendByteArray.cpp
// FUNCTION: 0x00580260
unsigned int Gff4::FlatFile::AppendByteArray(unsigned int count, const void *src)
{
    if (count == 0)
    {
        return (unsigned int)-1;
    }
    unsigned int r = AppendData(1, 1, src, true, count);
    refs.insert(RefMap::value_type(r, 0x80000000));
    return r;
}

namespace GraphicsStructures
{
// FUNCTION: 0x005802C0
int __cdecl ParseIndexList(const wchar_t *text, int indexType, void *out)
{
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << text;
    int n = 0;

    for (;;)
    {
        char c = (char)ss.AtEnd();
        while (c == 0)
        {
            int d = iswdigit(ss.Peek());
            if (d != 0)
                break;
            wchar_t ch;
            ss.stream.get(ch);
            c = (char)ss.AtEnd();
        }
        c = (char)ss.AtEnd();
        if (c == 1)
        {
            n = n * ((indexType != 0) ? 4 : 2);
            return n;
        }
        if (indexType == 0)
        {
            unsigned short v;
            ss.stream >> v;
            ((unsigned short *)out)[n] = v;
            n = n + 1;
        }
        else
        {
            if (indexType == 1)
            {
                unsigned int u;
                ss.stream >> u;
                ((unsigned int *)out)[n] = u;
            }
            n = n + 1;
        }
    }
}

// FUNCTION: 0x00580410
int __cdecl ParseVertexD3DColor(void *text, void *out)
{
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << (const wchar_t *)text;
    int count = 0;
    for (;;)
    {
        float a, r, g, b;
        wchar_t ch;
        if (ss.AtEnd() == 0)
        {
            do
            {
                if (iswdigit(ss.Peek()) != 0 || (wchar_t)ss.Peek() == L'.')
                    break;
                ss.stream.get(ch);
            } while (ss.AtEnd() == 0);
        }
        if (ss.AtEnd() == 1)
        {
            return count * 4;
        }
        ss.stream >> r;
        ss.stream >> g;
        ss.stream >> b;
        ss.stream >> a;
        unsigned int ia = DAO_FloatToInt(a);
        unsigned int ir = DAO_FloatToInt(r);
        unsigned int ig = DAO_FloatToInt(g);
        unsigned int ib = DAO_FloatToInt(b);
        ((unsigned int *)out)[count] = (((((ir & 0xff) | (ia << 8)) << 8) | (ig & 0xff)) << 8) | (ib & 0xff);
        count++;
    }
}

// FUNCTION: 0x005805A0
int __cdecl ParseVertexUDec3(void *text, void *out)
{
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << (const wchar_t *)text;
    int count = 0;
    for (;;)
    {
        if (ss.AtEnd() == 0)
        {
            do
            {
                if (iswdigit(ss.Peek()) != 0 || (wchar_t)ss.Peek() == L'.')
                    break;
                wchar_t ch;
                ss.stream.get(ch);
            } while (ss.AtEnd() == 0);
        }
        if (ss.AtEnd() == 1)
        {
            return count * 4;
        }
        int p = 0, q = 0, r = 0;
        ss.stream >> p;
        ss.stream >> q;
        ss.stream >> r;
        ((int *)out)[count] = ((((r & 0x3ff) << 10) | (q & 0x3ff)) << 10) | (p & 0x3ff);
        count++;
    }
}

// FUNCTION: 0x00580720
int __cdecl ParseVertexFloat16(const wchar_t *text, void *out, int count)
{
    int n;
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << text;
    int i = count;
    n = 0;
    for (;;)
    {
        while (!ss.AtEnd())
        {
            if (iswdigit(ss.Peek()) || (wchar_t)ss.Peek() == L'.' || (wchar_t)ss.Peek() == L'-')
            {
                break;
            }
            wchar_t ch;
            ss.stream.get(ch);
        }
        if (ss.AtEnd() == 1)
        {
            return n * i * 2;
        }
        int bytes;
        if (i > 0)
        {
            unsigned short *p = static_cast<unsigned short *>(out);
            do
            {
                float value;
                ss.stream >> value;
                Math::FloatsToHalfFloats(p, &value, 1);
                ++p;
            } while (--i);
            i = static_cast<volatile int &>(count);
            bytes = i * 2;
        }
        else
        {
            bytes = i * 2;
        }
        ++n;
        out = static_cast<char *>(out) + bytes;
    }
}

// FUNCTION: 0x00580890
int __cdecl ParseVertexInt16(const wchar_t *text, void *out, int count)
{
    int n;
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << text;
    int i = count;
    n = 0;
    for (;;)
    {
        while (!ss.AtEnd())
        {
            if (iswdigit(ss.Peek()) || (wchar_t)ss.Peek() == L'.' || (wchar_t)ss.Peek() == L'-')
            {
                break;
            }
            wchar_t ch;
            ss.stream.get(ch);
        }
        if (ss.AtEnd() == 1)
        {
            return n * i * 2;
        }
        int bytes;
        if (i > 0)
        {
            short *p = static_cast<short *>(out);
            do
            {
                short value;
                ss.stream >> value;
                *p++ = value;
            } while (--i);
            i = static_cast<volatile int &>(count);
            bytes = i * 2;
        }
        else
        {
            bytes = i * 2;
        }
        ++n;
        out = static_cast<char *>(out) + bytes;
    }
}

// FUNCTION: 0x005809F0
int __cdecl ParseVertexByte4(void *volatile text, void *out)
{
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << (const wchar_t *)text;
    int count = 0;
    for (;;)
    {
        while (ss.AtEnd() == 0)
        {
            if (iswdigit(ss.Peek()) || (short)ss.Peek() == 0x2e)
                break;
            wchar_t ch;
            ss.stream.get(ch);
        }
        if (ss.AtEnd() == 1)
            return count * 4;
        int i = 0;
        do
        {
            unsigned short v;
            ss.stream >> v;
            ((unsigned char *)out)[count * 4 + i] = (unsigned char)v;
            i++;
        } while (i < 4);
        count++;
    }
}

} // namespace GraphicsStructures

// FUNCTION: 0x00580B30
void GraphicsStructures::MeshXMLBuilder::WriteVertexAndIndexData(int a1, int a2, int a3, int a4, bool flag)
{
    Gff4::TemplateView tv;
    Gff4::FlatRef *r = &flatRef40;
    Gff4::FlatFile *file = r->file;
    SetOffsetById(*r, tv, 0x1f56, file->AppendByteArray((unsigned int)a3, (const void *)a1));
    SetByteById(*r, tv, 0x1f61, (unsigned char)flag);
    const void *indices = (const void *)a2;
    if ((unsigned int)a4 > 0)
    {
        Gff4::FlatFile *file2 = r->file;
        SetOffsetById(*r, tv, 0x1f57, file2->AppendByteArray((unsigned int)a4, indices));
    }
}

// From
// src/Rendering/0x00580BE0_GraphicsStructures_MeshChunkXMLBuilder_ReadAttributes.cpp
// FUNCTION: 0x00580BE0
void GraphicsStructures::MeshChunkXMLBuilder::ReadAttributes(void *attributeMap)
{
    AttributeMap &map = *(AttributeMap *)attributeMap;
    ECBase::ECString value;
    bool assigned = HasAttribute(map, L"Name") && !(value = map[L"Name"]).empty();
    if (assigned)
        SetName(value);
}

// FUNCTION: 0x00580D60
void GraphicsStructures::MeshBuilderXML2::EndElement(unsigned short *name)
{
    if (_wcsicmp(reinterpret_cast<const wchar_t *>(name), L"Meta") == 0)
    {
        field2C = false;
        return;
    }
    XMLBuilder *current = field1C.Back();
    int type = current->builderKind;
    if (type == 1)
    {
        MeshXMLBuilder *builder = static_cast<MeshXMLBuilder *>(field1C.Back());
        builder->Finish();
        field8 = builder->TakeModel();
        unsigned int count = field_F0.size();
        unsigned int offset = mesh.AddDwordArray(g_meshChunkTemplate, count,
                                                 static_cast<ECBase::ECDynArray<void *> &>(field_F0).DataOrNull());
        Gff4::FlatRef rootBuffer;
        Gff4::FlatRef *root = mesh.GetRootRef(&rootBuffer);
        Gff4::TemplateView viewBuffer;
        root->SetOffsetField(root->GetTemplateView(&viewBuffer)->FindFieldById(0x1f55), offset);
        field14 = true;
        delete builder;
    }
    else if ((current = field1C.Back())->builderKind == 2)
    {
        MeshChunkXMLBuilder *builder = static_cast<MeshChunkXMLBuilder *>(field1C.Back());
        builder->Finish();
        field34 = builder->s3.a;
        field38 = builder->s3.b;
        field3C = builder->s3.c;
        if (!builder->buildFailed)
            static_cast<MeshXMLBuilder *>(*static_cast<XMLBuilder **>(field1C.At(0)))->AddChunk(builder);
        else
            delete builder;
    }
    else if ((current = field1C.Back())->builderKind == 4)
    {
        StreamDataXMLBuilder *builder = static_cast<StreamDataXMLBuilder *>(field1C.Back());
        builder->graphicsDevice = reinterpret_cast<int>(device);
        if (builder->HasSemantic() == true)
            field40 = field40 > builder->GetElementCount() ? field40 : builder->GetElementCount();
        if (builder->IsSignaled() == true)
            builder->SetDword_0x5C(field40);
        builder->Finish();
        if (builder->isEmpty == 0)
        {
            XMLBuilder **parent = static_cast<XMLBuilder **>(field1C.At(field1C.size() - 2));
            static_cast<MeshChunkXMLBuilder *>(*parent)->AddStream(builder);
        }
        else
        {
            delete builder;
        }
    }
    field1C.pop_back();
}

namespace GraphicsStructures
{
// FUNCTION: 0x00580FB0
int __cdecl ParseVertexElement(const wchar_t *text, int declType, unsigned char *out)
{
    float *floatOut = reinterpret_cast<float *>(out);
    switch (declType)
    {
    case 0:
        return ParseFloatList(text, floatOut, 1);
    case 1:
        return ParseFloatList(text, floatOut, 2);
    case 2:
        return ParseFloatList(text, floatOut, 3);
    case 3:
        return ParseFloatList(text, floatOut, 4);
    case 4:
        return ParseVertexD3DColor(const_cast<wchar_t *>(text), out);
    case 5:
    case 8:
        return ParseVertexByte4(const_cast<wchar_t *>(text), out);
    case 6:
    case 9:
        return ParseVertexInt16(text, out, 2);
    case 7:
    case 10:
        return ParseVertexInt16(text, out, 4);
    default:
        return 0;
    case 0xd:
    case 0xe:
        return ParseVertexUDec3(const_cast<wchar_t *>(text), out);
    case 0xf:
        return ParseVertexFloat16(text, out, 2);
    case 0x10:
        return ParseVertexFloat16(text, out, 4);
    }
}

} // namespace GraphicsStructures

// folded in the exe with Stub::GetDword_0x28 (0x0055CBD0)
int GraphicsStructures::StreamDataXMLBuilder::GetStride()
{
    return stride;
}

// folded in the exe with Stub::GetDword_0x38 (0x00870300)
int GraphicsStructures::StreamDataXMLBuilder::GetPrimitiveType()
{
    return primitiveType;
}

// folded in the exe with GEvent::IsSignaled (0x00507270)
bool GraphicsStructures::StreamDataXMLBuilder::IsSignaled()
{
    return isIndexData;
}

// FUNCTION: 0x005810F0
GraphicsStructures::MeshXMLBuilder::MeshXMLBuilder(
    const Multithreading::SynchSafePointer<GraphicsStructures::Mesh> &modelPointer, Gff4::FlatRef flatRef)
    : XMLBuilder(1), model(modelPointer), flatRef40(flatRef)
{
}

// FUNCTION: 0x00581180
Multithreading::SynchSafePointer<GraphicsStructures::Mesh> GraphicsStructures::MeshXMLBuilder::TakeModel()
{
    Multithreading::SynchSafePointer<GraphicsStructures::Mesh> result(model);
    model = static_cast<GraphicsStructures::Mesh *>(0);
    return result;
}

// FUNCTION: 0x00581200
Multithreading::SynchSafePointer<GraphicsStructures::Mesh> GraphicsStructures::MeshBuilderXML2::TakeResult()
{
    if (!field14)
        return Multithreading::SynchSafePointer<Mesh>(0);
    Multithreading::SynchSafePointer<Mesh> local(field8);
    field14 = false;
    field8 = (Mesh *)0;
    return local;
}

// FUNCTION: 0x005812B0
void GraphicsStructures::MeshBuilderXML2::StartElement(unsigned short *element, unsigned short **attributeList)
{
    const wchar_t *name = reinterpret_cast<const wchar_t *>(element);
    const wchar_t **attributes = (const wchar_t **)attributeList;
    Gff4::FlatRef ref;
    if (_wcsicmp(name, L"Meta") == 0)
    {
        field2C = true;
    }
    else if (_wcsicmp(name, L"MODELMESHDATA") == 0)
    {
        field1C.push_back(new MeshXMLBuilder(
            Multithreading::SynchSafePointer<Mesh>(new Mesh(reinterpret_cast<int>(device))), *mesh.GetRootRef(&ref)));
        field1C.Back()->ReadAttributes(attributes);
    }
    else if (_wcsicmp(name, L"MESHGROUP") == 0)
    {
        void *offset = reinterpret_cast<void *>(mesh.AllocStruct(g_meshChunkTemplate, 0));
        field_F0.push_back(offset);
        field1C.push_back(new MeshChunkXMLBuilder(new MeshChunk,
                                                  *mesh.GetRefAtOffset(&ref, reinterpret_cast<unsigned int>(offset)),
                                                  field30, field34, field38, field3C));
        ++field30;
        field1C.Back()->ReadAttributes(attributes);
    }
    else if (_wcsicmp(name, L"DATA") == 0)
    {
        field1C.push_back(new StreamDataXMLBuilder);
        field1C.Back()->ReadAttributes(attributes);
    }
}

// FUNCTION: 0x00581550
GraphicsStructures::MeshBuilderXML2::~MeshBuilderXML2()
{
    field1C.DeleteAll(false);
}

// FUNCTION: 0x005815E0
void GraphicsStructures::MeshXMLBuilder::WriteIndexFormat()
{
    unsigned int buffer[5];
    flatRef40.SetStringField(2, &name);
    buffer[0] = model.Get()->indexFormat;
    flatRef40.SetDwordField(flatRef40.GetTemplateView(&buffer[1])->FindFieldById(0x1f60), &buffer[0]);
}

// FUNCTION: 0x00581640
void GraphicsStructures::MeshXMLBuilder::Finish()
{
    model.Get()->name = name;
    model.Get()->version = version;
    unsigned int indexBytes, vertexBytes, indexOffset;
    indexBytes = 0;
    vertexBytes = 0;
    indexOffset = 0;
    if (!chunks.empty())
    {
        bool submitFlag;
        submitFlag = false;
        MeshChunkXMLBuilder *firstChunk = chunks.front();
        model.Get()->indexFormat = firstChunk->streams.indexFormat;
        unsigned __int64 chunkBytes;
        std::vector<MeshChunkXMLBuilder *>::iterator it = chunks.begin();
        while (it != chunks.end())
        {
            ((MeshChunk *)(*it)->meshChunk)->baseVertex = 0;
            ((MeshChunk *)(*it)->meshChunk)->vertexByteOffset = vertexBytes;
            ((MeshChunk *)(*it)->meshChunk)->startIndex = indexOffset;

            chunkBytes = ((*it)->streams.indexFormat == 0 ? 2u : 4u) * (*it)->indexCount;
            indexBytes += 16 + static_cast<unsigned>(chunkBytes) - (static_cast<unsigned>(chunkBytes) & 15);
            chunkBytes = ((MeshChunk *)(*it)->meshChunk)->vertexSize * (*it)->vertexCount;
            vertexBytes += 16 + static_cast<unsigned>(chunkBytes) - (static_cast<unsigned>(chunkBytes) & 15);
            indexOffset += (*it)->indexCount;
            submitFlag = (*it)->allVertexStreamsInstanced;
            ++it;
        }
        void *vertices = ::operator new(vertexBytes);
        memset(vertices, 0, vertexBytes);
        void *indices = 0;
        if (indexBytes > 0)
        {
            indices = ::operator new(indexBytes);
            memset(indices, 0, indexBytes);
        }
        std::vector<MeshChunkXMLBuilder *>::iterator it2 = chunks.begin();
        while (it2 != chunks.end())
        {
            MeshChunkXMLBuilder *chunk = *it2;
            const unsigned vertexCount = chunk->vertexCount;
            MeshChunk *descriptor = ((MeshChunk *)chunk->meshChunk);
            const unsigned bytes = vertexCount * descriptor->vertexSize;
            memcpy((char *)vertices + descriptor->vertexByteOffset, chunk->buf58, bytes);
            if ((int)((MeshChunk *)chunk->meshChunk)->indexCount > 0)
            {
                int size = 2 + 2 * (chunk->streams.indexFormat != 0);
                memcpy((char *)indices + ((MeshChunk *)chunk->meshChunk)->startIndex * size, chunk->buf5c,
                       chunk->indexCount * size);
            }
            MeshChunk *chunkValue = static_cast<MeshChunk *>(chunk->TakeMeshChunk());
            model.Get()->chunks.push_back(chunkValue);
            ++it2;
        }
        WriteVertexAndIndexData((int)vertices, (int)indices, vertexBytes,
                                static_cast<const volatile unsigned &>(indexBytes), submitFlag);
        if (model.Get()->driver)
        {
            void *vb = model.Get()->driver->CreateVertexStream(vertices, vertexBytes, 2, 1, submitFlag, 0);
            model.Get()->deviceBuffer0 = static_cast<Graphics::RenderStream *>(vb);
            if (indexBytes > 0)
            {
                Graphics::GraphicsDriver *__restrict driver = model.Get()->driver;
                model.Get()->deviceBuffer1 =
                    driver->CreateIndexStream(indices, indexBytes, 2, model.Get()->indexFormat);
            }
            else
            {
                model.Get()->deviceBuffer1 = 0;
            }
        }
        ::operator delete(vertices);
        ::operator delete(indices);
    }
    WriteIndexFormat();
}

// From
// src/Rendering/0x00581A00_GraphicsStructures_MeshChunkXMLBuilder_WriteChunkHeader.cpp
// FUNCTION: 0x00581A00
void GraphicsStructures::MeshChunkXMLBuilder::WriteChunkHeader()
{
    Gff4::FlatRef *fr = (Gff4::FlatRef *)((char *)this + 0x78);
    fr->SetStringField(2, (char *)meshChunk + 4);

    unsigned int value;

    WriteDwordField(fr, 0x1f40, (const unsigned int *)((char *)meshChunk + 0x24));
    WriteDwordField(fr, 0x1f41, &vertexCount);
    WriteDwordField(fr, 0x1f42, &indexCount);

    value = primitiveType;
    WriteDwordField(fr, 0x1f43, &value);

    value = streams.indexFormat;
    WriteDwordField(fr, 0x1f44, &value);

    value = 0;
    WriteDwordField(fr, 0x1f45, &value);

    WriteDwordField(fr, 0x1f46, &static_cast<const MeshChunk *>(meshChunk)->vertexByteOffset);
    WriteDwordField(fr, 0x1f47, (const unsigned int *)((char *)meshChunk + 0x48));
    WriteDwordField(fr, 0x1f48, (const unsigned int *)((char *)meshChunk + 0x4c));
    WriteDwordField(fr, 0x1f49, &static_cast<const MeshChunk *>(meshChunk)->startIndex);

    value = static_cast<const MeshChunk *>(meshChunk)->instanceCount;
    WriteDwordField(fr, 0x1f62, &value);
}

// FUNCTION: 0x00581BE0
void GraphicsStructures::MeshChunkXMLBuilder::Finish()
{
    static_cast<MeshChunk *>(meshChunk)->name = name;

    if (streams.ids.size() == 0)
    {
        buildFailed = true;
        return;
    }

    unsigned int vertexStride = 0;
    VertexElement *elements = new VertexElement[streams.ids.size()];
    std::vector<DeclUsage> seenUsages;

    StreamDataXMLBuilder *countSource = streams.ids[0];
    StreamDataXMLBuilder *freqSource = streams.ids[0];
    vertexCount = freqSource->GetFrequency() * countSource->GetElementCount();
    if (vertexCount == 0)
    {
        delete[] elements;
        buildFailed = true;
        return;
    }

    bool hasIndices = false;
    unsigned int nextStreamIdx = 1;
    ECBase::ECDynArray<char *> extraBufs(0);
    ECBase::ECDynArray<int> extraCounts(0);
    ECBase::ECDynArray<int> extraStrides(0);
    ECBase::ECDynArray<int> extraFreqs(0);
    ECBase::ECDynArray<unsigned char> extraLooping(0);
    ECBase::ECDynArray<unsigned char> extraInstanced(0);

    bool allInstanced = true;
    StreamIterator it;
    for (it = streams.ids.begin(); it != streams.ids.end(); ++it)
    {
        if (!StreamAt(it)->HasSemantic() || !StreamAt(it)->IsInstanced())
        {
            allInstanced = false;
            break;
        }
    }

    unsigned int elemIdx = 0;
    for (it = streams.ids.begin(); it != streams.ids.end(); ++it)
    {
        if ((*it)->isEmpty == 1)
        {
            buildFailed = true;
            break;
        }
        if (StreamAt(it)->HasSemantic() == true)
        {
            bool isMain = false;
            if (allInstanced == true)
            {
                allVertexStreamsInstanced = true;
                static_cast<MeshChunk *>(meshChunk)->instanceCount = StreamAt(it)->GetElementCount();
                isMain = true;
            }
            else if (StreamAt(it)->GetFrequency() == 1 && StreamAt(it)->IsInstanced() != true &&
                     StreamAt(it)->IsLooping() != true)
            {
                isMain = true;
            }
            if (isMain)
            {
                elements[elemIdx].stream = 0;
                elements[elemIdx].offset = vertexStride;
                vertexStride += StreamAt(it)->GetStride();
            }
            else
            {
                elements[elemIdx].stream = nextStreamIdx++;
                elements[elemIdx].offset = 0;
                // The builder queries both virtual accessors again for the allocation.
                int streamBytes = StreamAt(it)->GetElementCount() * StreamAt(it)->GetStride();
                (void)streamBytes;
                StreamDataXMLBuilder *countSource = StreamAt(it);
                StreamDataXMLBuilder *strideSource = StreamAt(it);
                char *buf = new char[strideSource->GetStride() * countSource->GetElementCount()];
                memset(buf, 0, StreamAt(it)->GetElementCount() * StreamAt(it)->GetStride());
                extraBufs.push_back(buf);
                extraStrides.push_back(StreamAt(it)->GetStride());
                extraFreqs.push_back(StreamAt(it)->GetFrequency());
                extraCounts.push_back(StreamAt(it)->GetElementCount());
                if (StreamAt(it)->GetFrequency() == 1)
                {
                    if (StreamAt(it)->IsLooping() == true)
                    {
                        extraLooping.push_back(1);
                        extraInstanced.push_back(0);
                    }
                    else if (StreamAt(it)->IsInstanced() == true)
                    {
                        extraLooping.push_back(0);
                        extraInstanced.push_back(1);
                    }
                    else
                    {
                        extraLooping.push_back(0);
                        extraInstanced.push_back(0);
                    }
                }
                else
                {
                    extraLooping.push_back(0);
                    extraInstanced.push_back(0);
                }
            }
            elements[elemIdx].type = StreamAt(it)->GetDataType();
            elements[elemIdx].usage = StreamAt(it)->GetUsage();
            elements[elemIdx].usageIndex =
                (int)std::count(seenUsages.begin(), seenUsages.end(), static_cast<DeclUsage>(StreamAt(it)->GetUsage()));
            seenUsages.push_back(static_cast<DeclUsage>(StreamAt(it)->GetUsage()));
            ++elemIdx;
            continue;
        }
        if (StreamAt(it)->IsSignaled() == true)
        {
            hasIndices = true;
            indexCount = StreamAt(it)->GetIndexCount();
            streams.indexFormat = StreamAt(it)->GetIndexType();
            primitiveType = StreamAt(it)->GetPrimitiveType();
        }
    }

    if (buildFailed == true)
    {
        delete[] elements;
        unsigned int count = extraBufs.InlineSize();
        for (unsigned int i = 0; i < count; ++i)
        {
            delete[] extraBufs[i];
        }
        return;
    }

    unsigned int numElements = (unsigned int)streams.ids.size();
    if (hasIndices == true)
    {
        --numElements;
    }
    elements[numElements].stream = -1;

    static_cast<MeshChunk *>(meshChunk)->vertexSize = vertexStride;
    static_cast<MeshChunk *>(meshChunk)->storedVertexCount = vertexCount;
    static_cast<MeshChunk *>(meshChunk)->indexCount = indexCount;
    static_cast<MeshChunk *>(meshChunk)->primitiveType = primitiveType;
    static_cast<MeshChunk *>(meshChunk)->indexFormat = streams.indexFormat;

    if (!LogOptimization())
    {
        buildFailed = true;
    }

    Math::Vector4f minPos(0.0f, 0.0f, 0.0f);
    Math::Vector4f maxPos(0.0f, 0.0f, 0.0f);
    bool firstPos = true;

    buf58 = new char[vertexCount * vertexStride];
    memset(buf58, 0, vertexCount * vertexStride);
    buf5c = new char[(streams.indexFormat != 0 ? 4 : 2) * indexCount];
    memset(buf5c, 0, (streams.indexFormat != 0 ? 4 : 2) * indexCount);

    StreamIterator indexIter;
    unsigned int declIdx = 0;
    for (it = streams.ids.begin(); it != streams.ids.end(); ++it)
    {
        if (StreamAt(it)->HasSemantic())
        {
            for (int v = 0; v < StreamAt(it)->GetElementCount(); ++v)
            {
                bool isMain = false;
                if (allInstanced == true)
                {
                    isMain = true;
                }
                else if (StreamAt(it)->GetFrequency() == 1 && StreamAt(it)->IsInstanced() != true &&
                         StreamAt(it)->IsLooping() != true)
                {
                    isMain = true;
                }
                if (isMain)
                {
                    memcpy(buf58 + elements[declIdx].offset + v * vertexStride,
                           (char *)StreamAt(it)->GetColumnCount() + v * StreamAt(it)->GetStride(),
                           StreamAt(it)->GetStride());
                    if (elements[declIdx].usage == 0)
                    {
                        Math::Vector4f pos(0.0f, 0.0f, 0.0f);
                        if (elements[declIdx].type == 3 || elements[declIdx].type == 2)
                        {
                            const float *xyz = reinterpret_cast<const float *>(
                                reinterpret_cast<const char *>(StreamAt(it)->GetColumnCount()) +
                                v * StreamAt(it)->GetStride());
                            Math::Vector4f tmp;
                            if (!xyz)
                            {
                                memset(&tmp.x, 0, 3 * sizeof(float));
                            }
                            else
                            {
                                memcpy(&tmp.x, xyz, 3 * sizeof(float));
                            }
                            pos.v = tmp.v;
                        }
                        else if (elements[declIdx].type == 0x10)
                        {
                            ConvertFloat16ToFloat32(&pos.x,
                                                    (unsigned short *)((char *)StreamAt(it)->GetColumnCount() +
                                                                       v * StreamAt(it)->GetStride()),
                                                    3);
                        }
                        if (firstPos)
                        {
                            firstPos = false;
                            maxPos.x = pos.x;
                            maxPos.y = pos.y;
                            maxPos.z = pos.z;
                            minPos.v = maxPos.v;
                        }
                        else
                        {
                            minPos.v = _mm_min_ps(minPos.v, pos.v);
                            maxPos.v = _mm_max_ps(maxPos.v, pos.v);
                        }
                    }
                }
                else
                {
                    memcpy(extraBufs[elements[declIdx].stream - 1] + v * StreamAt(it)->GetStride(),
                           (char *)StreamAt(it)->GetColumnCount() + v * StreamAt(it)->GetStride(),
                           StreamAt(it)->GetStride());
                }
            }
        }
        else
        {
            indexIter = it;
        }
        ++declIdx;
    }

    Math::Vector4f sum;
    sum.v = _mm_add_ps(minPos.v, maxPos.v);
    float cx = (float)(sum.x * 0.5);
    float cy = (float)(sum.y * 0.5);
    float cz = (float)(sum.z * 0.5);
    Math::Vector4f center(cx, cy, cz);
    Math::Vector4f diff;
    diff.v = _mm_sub_ps(minPos.v, center.v);
    float radius = sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);

    Math::Sphere sphere(&center, &radius);
    Math::AABB aabb;
    aabb.min.v = minPos.v;
    aabb.max.v = maxPos.v;
    static_cast<MeshChunk *>(meshChunk)->SetBounds(&sphere, &aabb);

    VertexElement *grouped = GroupVertexElementsByStream(elements, numElements);
    static_cast<MeshChunk *>(meshChunk)->vertexElements = grouped;

    if (hasIndices == true)
    {
        memcpy(buf5c, (void *)StreamAt(indexIter)->GetColumnCount(), (streams.indexFormat != 0 ? 4 : 2) * indexCount);
    }

    unsigned int minIdx = 0xFFFFFFFF;
    unsigned int maxIdx = 0;
    if (streams.indexFormat == 1)
    {
        FindIndexRange32(reinterpret_cast<const unsigned int *>(buf5c), indexCount, minIdx, maxIdx);
    }
    else
    {
        FindIndexRange16(reinterpret_cast<const unsigned short *>(buf5c), indexCount, minIdx, maxIdx);
    }
    static_cast<MeshChunk *>(meshChunk)->minVertexIndex = minIdx;
    static_cast<MeshChunk *>(meshChunk)->vertexCount = maxIdx - minIdx + 1;

    if (static_cast<MeshChunk *>(meshChunk)->indexData != 0)
    {
        delete[] static_cast<char *>(static_cast<MeshChunk *>(meshChunk)->indexData);
    }
    static_cast<MeshChunk *>(meshChunk)->indexData = new char[vertexCount * vertexStride];
    memset(static_cast<MeshChunk *>(meshChunk)->indexData, 0, vertexCount * vertexStride);
    memcpy(static_cast<MeshChunk *>(meshChunk)->indexData, buf58,
           static_cast<MeshChunk *>(meshChunk)->storedVertexCount * static_cast<MeshChunk *>(meshChunk)->vertexSize);

    if (static_cast<MeshChunk *>(meshChunk)->vertexData != 0)
    {
        delete[] static_cast<char *>(static_cast<MeshChunk *>(meshChunk)->vertexData);
        static_cast<MeshChunk *>(meshChunk)->vertexData = 0;
    }
    if (hasIndices)
    {
        static_cast<MeshChunk *>(meshChunk)->vertexData = new char[(streams.indexFormat != 0 ? 4 : 2) * indexCount];
        memset(static_cast<MeshChunk *>(meshChunk)->vertexData, 0, (streams.indexFormat != 0 ? 4 : 2) * indexCount);
        memcpy(static_cast<MeshChunk *>(meshChunk)->vertexData, buf5c, (streams.indexFormat != 0 ? 4 : 2) * indexCount);
    }

    static_cast<MeshChunk *>(meshChunk)->vertexByteOffset = s3.b;
    static_cast<MeshChunk *>(meshChunk)->startIndex = s3.c;

    if (flatRef.file != 0)
    {
        WriteChunkHeader();
        WriteVertexDeclarators(reinterpret_cast<const VertexDeclarator *>(grouped), (unsigned int)streams.ids.size());
        Math::Vector4f sp(sphere.center.x, sphere.center.y, sphere.center.z, sphere.radius);
        Math::Vector4f bmax(aabb.max.x, aabb.max.y, aabb.max.z, 1.0f);
        Math::Vector4f bmin(aabb.min.x, aabb.min.y, aabb.min.z, 1.0f);
        WriteBounds(&bmin.x, &bmax.x, &sp.x);
    }

    // Chunk records advance to the next 16-byte boundary, even for aligned lengths.
    unsigned __int64 chunkBytes = (streams.indexFormat != 0 ? 4u : 2u) * indexCount;
    s3.a = 16 + static_cast<unsigned>(chunkBytes) - (static_cast<unsigned>(chunkBytes) & 15);
    chunkBytes = static_cast<MeshChunk *>(meshChunk)->vertexSize * vertexCount;
    s3.b += 16 + static_cast<unsigned>(chunkBytes) - (static_cast<unsigned>(chunkBytes) & 15);
    s3.c += indexCount;
}

// FUNCTION: 0x00582CD0
void GraphicsStructures::MeshBuilderXML2::DefineMeshTemplates()
{
    Gff4::Template decl(0x6c636564);
    AddMeshField(decl, 0x1f5a, 5);
    AddMeshField(decl, 0x1f5b, 5);
    AddMeshField(decl, 0x1f5c, 4);
    AddMeshField(decl, 0x1f5d, 4);
    AddMeshField(decl, 0x1f5e, 4);
    AddMeshField(decl, 0x1f5f, 4);
    g_meshVertexDeclaratorTemplate = mesh.AddAlignedTemplate(&decl);

    Gff4::Template bnds(0x73646e62);
    AddMeshField(bnds, 0x1f51, 0xc);
    AddMeshField(bnds, 0x1f52, 0xc);
    AddMeshField(bnds, 0x1f53, 0xc);
    g_meshChunkBoundsTemplate = mesh.AddAlignedTemplate(&bnds);

    Gff4::Template strm(0x6d727473);
    AddMeshField(strm, 0x1f58, 0x80000000);
    AddMeshField(strm, 0x1f4c, 4);
    AddMeshField(strm, 0x1f4d, 4);
    AddMeshField(strm, 0x1f4e, 4);
    AddMeshField(strm, 0x1f4f, 0);
    AddMeshField(strm, 0x1f50, 0);
    s_additionalStreamTemplate = mesh.AddAlignedTemplate(&strm);

    Gff4::Template chnk(0x6b6e6863);
    AddMeshField(chnk, 2, 0xe);
    AddMeshField(chnk, 8000, 4);
    AddMeshField(chnk, 0x1f41, 4);
    AddMeshField(chnk, 0x1f42, 4);
    AddMeshField(chnk, 0x1f43, 4);
    AddMeshField(chnk, 0x1f44, 4);
    AddMeshField(chnk, 0x1f45, 4);
    AddMeshField(chnk, 0x1f46, 4);
    AddMeshField(chnk, 0x1f47, 4);
    AddMeshField(chnk, 0x1f48, 4);
    AddMeshField(chnk, 0x1f49, 4);
    AddMeshField(chnk, 0x1f54, g_meshChunkBoundsTemplate | 0x40000000);
    AddMeshField(chnk, 0x1f4b, s_additionalStreamTemplate | 0xc0000000);
    AddMeshField(chnk, 0x1f59, g_meshVertexDeclaratorTemplate | 0xc0000000);
    AddMeshField(chnk, 0x1f62, 4);
    g_meshChunkTemplate = mesh.AddAlignedTemplate(&chnk);

    Gff4::Template root(0x6873656d);
    AddMeshField(root, 2, 0xe);
    AddMeshField(root, 0x1f60, 4);
    AddMeshField(root, 0x1f55, g_meshChunkTemplate | 0xe0000000);
    AddMeshField(root, 0x1f56, 0x80000000);
    AddMeshField(root, 0x1f61, 0);
    AddMeshField(root, 0x1f57, 0x80000000);
    mesh.SetRootTemplate(&root);
}

// FUNCTION: 0x005831F0
GraphicsStructures::MeshBuilderXML2::MeshBuilderXML2(XMLParser2::IXMLParser *parser, void *device)
    : XMLParser2::XMLBuilderBase(parser), field8(0), device(device), field14(false), field1C(0), field2C(false),
      field30(0), field34(0), field38(0), field3C(0), field40(0), mesh(0x4853454d, 0x312e3056), field_F0(0)
{
    DefineMeshTemplates();
}

// Built at startup (0x00ACFB40..0x00ACFD20; atexit destructors 0x00AD6040..0x00AD6130).
static ECBase::ECString s_meshGffExtension(L".gff");
static ECBase::ECString s_vertexDataTag(L"VertexData");
static ECBase::ECString s_indexDataTag(L"IndexData");
static ECBase::ECString s_indexFormatTag(L"IndexFormat");
static ECBase::ECString s_nameTag(L"Name");
static ECBase::ECString s_versionTag(L"Version");
static ECBase::ECString s_mmdInternalsTag(L"MMDInternals");
static ECBase::ECString s_meshGroupsTag(L"MeshGroups");
static ECBase::ECString s_meshGroupTag(L"MeshGroup");
static ECBase::ECString s_addlStreamsTag(L"AddlStreams");
static ECBase::ECString s_addlVertexSizesTag(L"AddlVertexSizes");
static ECBase::ECString s_addlElemCountsTag(L"AddlElemCounts");
static ECBase::ECString s_addlFreqsTag(L"AddlFreqs");
static ECBase::ECString s_addlLoopsTag(L"AddlLoops");
static ECBase::ECString s_addlInstancedTag(L"AddlInstanced");
static ECBase::ECString s_vertexDeclsTag(L"VertexDecls");

// FUNCTION: 0x00ACFB40 `dynamic initializer for 's_meshGffExtension''
// FUNCTION: 0x00AD6040 `dynamic atexit destructor for 's_meshGffExtension''
// FUNCTION: 0x00ACFB60 `dynamic initializer for 's_vertexDataTag''
// FUNCTION: 0x00AD6050 `dynamic atexit destructor for 's_vertexDataTag''
// FUNCTION: 0x00ACFB80 `dynamic initializer for 's_indexDataTag''
// FUNCTION: 0x00AD6060 `dynamic atexit destructor for 's_indexDataTag''
// FUNCTION: 0x00ACFBA0 `dynamic initializer for 's_indexFormatTag''
// FUNCTION: 0x00AD6070 `dynamic atexit destructor for 's_indexFormatTag''
// FUNCTION: 0x00ACFBC0 `dynamic initializer for 's_nameTag''
// FUNCTION: 0x00AD6080 `dynamic atexit destructor for 's_nameTag''
// FUNCTION: 0x00ACFBE0 `dynamic initializer for 's_versionTag''
// FUNCTION: 0x00AD6090 `dynamic atexit destructor for 's_versionTag''
// FUNCTION: 0x00ACFC00 `dynamic initializer for 's_mmdInternalsTag''
// FUNCTION: 0x00AD60A0 `dynamic atexit destructor for 's_mmdInternalsTag''
// FUNCTION: 0x00ACFC20 `dynamic initializer for 's_meshGroupsTag''
// FUNCTION: 0x00AD60B0 `dynamic atexit destructor for 's_meshGroupsTag''
// FUNCTION: 0x00ACFC40 `dynamic initializer for 's_meshGroupTag''
// FUNCTION: 0x00AD60C0 `dynamic atexit destructor for 's_meshGroupTag''
// FUNCTION: 0x00ACFC60 `dynamic initializer for 's_addlStreamsTag''
// FUNCTION: 0x00AD60D0 `dynamic atexit destructor for 's_addlStreamsTag''
// FUNCTION: 0x00ACFC80 `dynamic initializer for 's_addlVertexSizesTag''
// FUNCTION: 0x00AD60E0 `dynamic atexit destructor for 's_addlVertexSizesTag''
// FUNCTION: 0x00ACFCA0 `dynamic initializer for 's_addlElemCountsTag''
// FUNCTION: 0x00AD60F0 `dynamic atexit destructor for 's_addlElemCountsTag''
// FUNCTION: 0x00ACFCC0 `dynamic initializer for 's_addlFreqsTag''
// FUNCTION: 0x00AD6100 `dynamic atexit destructor for 's_addlFreqsTag''
// FUNCTION: 0x00ACFCE0 `dynamic initializer for 's_addlLoopsTag''
// FUNCTION: 0x00AD6110 `dynamic atexit destructor for 's_addlLoopsTag''
// FUNCTION: 0x00ACFD00 `dynamic initializer for 's_addlInstancedTag''
// FUNCTION: 0x00AD6120 `dynamic atexit destructor for 's_addlInstancedTag''
// FUNCTION: 0x00ACFD20 `dynamic initializer for 's_vertexDeclsTag''
// FUNCTION: 0x00AD6130 `dynamic atexit destructor for 's_vertexDeclsTag''
