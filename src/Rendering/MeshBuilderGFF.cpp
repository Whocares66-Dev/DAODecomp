// The original translation unit of the object 0x0057EEB0..0x0057F4C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/MeshBuilderGFF.h"
#include "Resources.h"
#include "GraphicsStructures/Mesh.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "GraphicsStructures/MeshChunk.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Gff4/ListReader.h"
#include "Gff4/GenericRef.h"
#include "Gff4/Field.h"

namespace GraphicsStructures
{
bool __fastcall ReadMesh(MeshBuilderGFF *, int, Gff4::StructReader, Resources *);

}

inline Resources::~Resources()
{
    Release();
}

extern const unsigned int DAT_00AF046C;

void *operator new(unsigned int);

#include <new>
#include "VC8StringOperations.h"
#include "GraphicsStructures/PHYToBlueprintBuilder.h"
#include "Physics/BoxShapePrototype.h"
#include "Physics/CapsuleShapePrototype.h"
#include "Physics/ConvexShapePrototype.h"
#include "Physics/MeshShapePrototype.h"
#include "Physics/SphereShapePrototype.h"

__forceinline void *operator new(size_t, int *storage)
{
    return storage;
}

class JointDeleteView
{
  public:
    virtual void Release(int);
};

class CookedStream
{
  public:
    virtual void Process(int);
};

template __declspec(noinline) void ECBase::PoolString::resize(ECBase::PoolString::size_type);

template __declspec(noinline) void std::vector<unsigned int>::resize(size_type);

template __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int &);

template <>
GraphicsStructures::ObjectBlueprint *Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>::Get();

struct D6DriveData
{
    unsigned driveType;
    float spring, damping, forceLimit;
};

namespace Physics
{
__declspec(noinline) void __fastcall CopyJointLimitSoftDesc(void *, void *, float *d, float *s);

__declspec(noinline) void __fastcall CopyJointSpringDesc(void *, void *, float *d, float *s);

} // namespace Physics

#include "GraphicsStructures/MeshChunkXMLBuilder.h"
#include "Gff4/FlatFile.h"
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

namespace GraphicsStructures
{
// The matched chunk reader consumes its two stack arguments. Its caller also supplies the builder in ECX.
bool __stdcall ReadMeshChunk(Gff4::StructReader, MeshChunk *);

typedef bool(__thiscall *ReadChunkWithBuilder)(MeshBuilderGFF *, Gff4::StructReader, MeshChunk *);

static __forceinline unsigned int ListCount(const Gff4::StructReader::ListPointer &list)
{
    if (list.data && list.offset != ~0u)
        return *reinterpret_cast<const unsigned int *>(list.data + list.offset);
    return 0;
}

static __forceinline Gff4::ListReader ReadChunks(Gff4::StructReader &reader, Gff4::Field *field)
{
    int offset;
    if (field && (offset = *reinterpret_cast<int *>(reader.dataPtr + field->offset)) != -1)
    {
        unsigned int type = static_cast<unsigned short>(field->typeWord);
        unsigned int image = reinterpret_cast<unsigned int>(reader.image);
        return Gff4::ListReader(image + reader.image->dataBase + offset, image, reader.imageSize, type);
    }
    return Gff4::ListReader(0, 0, 0, 0);
}
} // namespace GraphicsStructures

// FUNCTION: 0x0057EEB0
GraphicsStructures::MeshBuilderGFF::~MeshBuilderGFF()
{
}

// FUNCTION: 0x0057EEE0
bool __fastcall GraphicsStructures::ReadMesh(MeshBuilderGFF *builder, int, Gff4::StructReader structReader, Resources *)
{
    bool result = true;
    Gff4::Field *field;
    {
        const wchar_t *defaultName = 0;
        field = structReader.GetTemplateView().FindFieldById(2);
        const wchar_t *name = static_cast<const wchar_t *>(structReader.ReadStringPtr(field, &defaultName));
        builder->mesh.Get()->name.Assign(name);
    }
    {
        unsigned int defaultDword = 0;
        field = structReader.GetTemplateView().FindFieldById(0x1f60);
        builder->mesh.Get()->indexFormat = structReader.ReadDword(field, &defaultDword);
    }

    Gff4::StructReader::ListPointer indexList, vertexList;
    {
        Gff4::StructReader::ListPointer tmp;
        field = structReader.GetTemplateView().FindFieldById(0x1f57);
        structReader.MakeListReader(&tmp, field);
        indexList = tmp;
    }
    builder->mesh.Get()->indexByteSize = ListCount(indexList);

    {
        Gff4::StructReader::ListPointer tmp;
        field = structReader.GetTemplateView().FindFieldById(0x1f56);
        structReader.MakeListReader(&tmp, field);
        vertexList = tmp;
    }

    unsigned char defaultByte = 0;
    field = structReader.GetTemplateView().FindFieldById(0x1f61);
    bool vertexStreamFlag = structReader.ReadByte(field, &defaultByte) != 0;
    builder->mesh.Get()->vertexByteSize = ListCount(vertexList);

    field = structReader.GetTemplateView().FindFieldById(0x1f55);
    Gff4::ListReader chunkList = ReadChunks(structReader, field);
    unsigned int i = 0;
    while (i < (chunkList.first ? *chunkList.first : 0))
    {
        // At 0x004D5120 the four returned words describe a GenericRef.
        typedef Gff4::GenericRef (Gff4::ListReader::*ReadElement)(unsigned int);
        ReadElement readElement = reinterpret_cast<ReadElement>(&Gff4::ListReader::GetStructReader);
        Gff4::StructReader chunkReader;
        (chunkList.*readElement)(i).GetStructReader(reinterpret_cast<unsigned int *>(&chunkReader));
        MeshChunk *chunk = new MeshChunk;
        builder->mesh.Get()->chunks.push_back(chunk);
        if (!reinterpret_cast<ReadChunkWithBuilder>(&ReadMeshChunk)(builder, chunkReader, chunk))
            result = false;
        ++i;
    }

    Mesh *mesh = builder->mesh.Get();
    if (mesh->indexByteSize > 0)
    {
        builder->mesh.Get()->deviceBuffer1 =
            static_cast<Graphics::GraphicsDriver *>(builder->graphicsDriver)
                ->CreateIndexStream(indexList.data + indexList.offset + sizeof(unsigned int),
                                    (unsigned int)mesh->indexByteSize, 2, (unsigned int)mesh->indexFormat);
    }

    mesh = builder->mesh.Get();
    if (mesh->vertexByteSize > 0)
    {
        builder->mesh.Get()->deviceBuffer0 =
            static_cast<Graphics::GraphicsDriver *>(builder->graphicsDriver)
                ->CreateVertexStream(vertexList.data + vertexList.offset + sizeof(unsigned int),
                                     (unsigned int)mesh->vertexByteSize, 2, 1, vertexStreamFlag, false);
    }

    return result;
}

// From
// src/Rendering/0x0057F280_GraphicsStructures_MeshBuilderGFF_MeshBuilderGFF.cpp
// FUNCTION: 0x0057F280
GraphicsStructures::MeshBuilderGFF::MeshBuilderGFF(void *owner)
{
    this->graphicsDriver = owner;
}

// From src/Rendering/0x0057F2A0_GraphicsStructures_MeshBuilderGFF_Load.cpp
// FUNCTION: 0x0057F2A0
bool GraphicsStructures::MeshBuilderGFF::Load(const void *resourceName)
{
    Resources res = Resources::Find(*(const ECBase::ECString *)resourceName, DAT_00AF046C);
    bool result = false;
    if (res.resource)
    {
        unsigned int size = res.Size();
        Gff4::ImageView imageRange(res.Data(), size);
        if (imageRange.IsValid())
        {
            mesh = Multithreading::SynchSafePointer<Mesh>(new Mesh(reinterpret_cast<int>(graphicsDriver)));
            Gff4::StructReader reader;
            imageRange.GetRootStructReader(&reader);
            result = ReadMesh(this, (int)reader.dataPtr, reader, &res);
        }
    }
    return result;
}

namespace GraphicsStructures
{
// folded in the exe with GraphicsStructures::PHYToBlueprintBuilder::GetBlueprint (0x0057F3F0)
Multithreading::SynchSafePointer<Mesh> MeshBuilderGFF::GetMesh()
{
    return mesh;
}

} // namespace GraphicsStructures

// From
// src/Physics/0x0057F3F0_GraphicsStructures_PHYToBlueprintBuilder_GetBlueprint.cpp
// FUNCTION: 0x0057F3F0
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> GraphicsStructures::PHYToBlueprintBuilder::
    GetBlueprint()
{
    return Multithreading::SynchSafePointer<ObjectBlueprint>(data);
}

// From
// src/Rendering/0x0057F410_GraphicsStructures_MeshChunkXMLBuilder_StartChildElement.cpp
// FUNCTION: 0x0057F410
void *GraphicsStructures::MeshChunkXMLBuilder::StartChildElement(const wchar_t *name, void *attrs)
{
    if (_wcsicmp(name, L"Data") == 0)
    {
        StreamDataXMLBuilder *b = new StreamDataXMLBuilder(attrs);
        StreamSubObject *sub = 0;
        if (b != 0)
        {
            sub = (StreamSubObject *)((char *)b + 8);
        }
        sub->vf4(attrs);
        return sub;
    }
    return 0;
}
