#include "GraphicsStructures/MeshChunkXMLBuilder.h"
#include "GraphicsStructures/MeshChunk.h"
#include "Gff4/FlatFile.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#include "ECBase/ECString.h"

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
} // namespace Gff4

namespace Gff4
{
struct FlatListRef
{
    FlatFile *file;
    int offset;
    unsigned int index;
    __forceinline void GetElement(FlatRef &ref, unsigned int i, TemplateView &view);
    unsigned int GetCount()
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
};
} // namespace Gff4

namespace Gff4
{
__forceinline void FlatListRef::GetElement(FlatRef &ref, unsigned int i, TemplateView &view)
{
    ref.Set(file, index, file->GetTemplateView(&view, index)->GetStructSize() * i + offset + 4);
}
} // namespace Gff4

extern unsigned int g_meshVertexDeclaratorTemplate;

namespace GraphicsStructures
{
__forceinline unsigned int AllocStructList(Gff4::FlatFile *file, unsigned int templateIndex, unsigned int count)
{
    return file->AllocStructArray(templateIndex, count, 0);
}
} // namespace GraphicsStructures

namespace GraphicsStructures
{
__forceinline void WriteVertexDeclaratorElement(const VertexDeclarator &e, Gff4::FlatRef &ref, unsigned int &value,
                                                Gff4::VertexDeclarationViews &views)
{
    ref.SetDwordField(ref.GetTemplateView(&views.stream)->FindFieldById(0x1f5a), e.stream);
    ref.SetDwordField(ref.GetTemplateView(&views.offset)->FindFieldById(0x1f5b), e.offset);
    ref.SetDwordField(ref.GetTemplateView(&views.type)->FindFieldById(0x1f5c), (value = e.type));
    ref.SetDwordField(ref.GetTemplateView(&views.usage)->FindFieldById(0x1f5d), (value = e.usage));
    ref.SetDwordField(ref.GetTemplateView(&views.usageIndex)->FindFieldById(0x1f5e), e.usageIndex);
    ref.SetDwordField(ref.GetTemplateView(&views.method)->FindFieldById(0x1f5f), e.method);
}
} // namespace GraphicsStructures

void _invalid_parameter_noinfo();

#include "ECBase/ECStringHashParams.h"
typedef stdext::hash_map<ECBase::ECString, ECBase::ECString, ECBase::ECHashParams<ECBase::ECString> > XMLAttributeMap;
// out of line in the exe: the attribute map's operator[] 0x004889D0
template <> ECBase::ECString &XMLAttributeMap::operator[](const ECBase::ECString &key);
// and its lower_bound 0x00A28B50 (a member of the hash table base)
typedef XMLAttributeMap::_Mybase XMLAttributeHash;
template <> XMLAttributeHash::iterator XMLAttributeHash::lower_bound(const ECBase::ECString &key);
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
    int out[4];
    fr->SetDwordField(fr->GetTemplateView(out)->FindFieldById(id), v);
}

namespace
{
// Preserve the by-value argument construction used by the attribute-map ABI.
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

// From
// src/Rendering/0x0057F640_GraphicsStructures_MeshChunkXMLBuilder_TakeMeshChunk.cpp
// FUNCTION: 0x0057F640
void *GraphicsStructures::MeshChunkXMLBuilder::TakeMeshChunk()
{
    void *result = meshChunk;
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
        void *streamBuilder = child ? (void *)((char *)child - 8) : 0;
        if (*((char *)streamBuilder + 0x59) == 0)
        {
            MeshChunkXMLBuilder *self = this;
            self->AddStream((ChunkElement *)streamBuilder);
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

// From
// src/Rendering/0x0057FA10_GraphicsStructures_MeshChunkXMLBuilder_WriteBounds.cpp
// FUNCTION: 0x0057FA10
void GraphicsStructures::MeshChunkXMLBuilder::WriteBounds(const float *boxMin, const float *boxMax, const float *sphere)
{
    int local1c[3];
    int local10[4];
    Gff4::FlatRef *ref = (Gff4::FlatRef *)local1c;

    flatRef.GetFieldRefById(local1c, 0x1f54);

    ref->SetVector4Field(ref->GetTemplateView(local10)->FindFieldById(0x1f51), boxMin);
    ref->SetVector4Field(ref->GetTemplateView(local10)->FindFieldById(0x1f52), boxMax);
    ref->SetVector4Field(ref->GetTemplateView(local10)->FindFieldById(0x1f53), sphere);
}

// From
// src/Rendering/0x0057FAB0_GraphicsStructures_MeshChunkXMLBuilder_MeshChunkXMLBuilder.cpp
// FUNCTION: 0x0057FAB0
GraphicsStructures::MeshChunkXMLBuilder::~MeshChunkXMLBuilder()
{
    delete meshChunk;
    for (std::vector<ChunkElement *>::const_iterator it = streams.ids.begin(); it != streams.ids.end(); ++it)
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
    flatRef.file->GetOffsetFirstRefAt(&output.list, output.offset);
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

// From
// src/Rendering/0x005800F0_GraphicsStructures_MeshChunkXMLBuilder_MeshChunkXMLBuilder.cpp
// FUNCTION: 0x005800F0
GraphicsStructures::MeshChunkXMLBuilder::MeshChunkXMLBuilder(void *meshChunk_, Gff4::FlatRef flatRef_, int a5, int a,
                                                             int b, int c)
    : XMLBuilder(2), meshChunk((ChunkElement *)meshChunk_), a5Field(a5)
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
    flatRef.field8 = flatRef_.field8;
    allVertexStreamsInstanced = false;
}

// From
// src/Rendering/0x00580250_GraphicsStructures_MeshChunkXMLBuilder_AddStream.cpp
// FUNCTION: 0x00580250
void GraphicsStructures::MeshChunkXMLBuilder::AddStream(ChunkElement *streamBuilder)
{
    streams.ids.push_back(streamBuilder);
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

    WriteDwordField(fr, 0x1f46, &reinterpret_cast<const MeshChunk *>(meshChunk)->vertexByteOffset);
    WriteDwordField(fr, 0x1f47, (const unsigned int *)((char *)meshChunk + 0x48));
    WriteDwordField(fr, 0x1f48, (const unsigned int *)((char *)meshChunk + 0x4c));
    WriteDwordField(fr, 0x1f49, &reinterpret_cast<const MeshChunk *>(meshChunk)->startIndex);

    value = reinterpret_cast<const MeshChunk *>(meshChunk)->instanceCount;
    WriteDwordField(fr, 0x1f62, &value);
}

// FUNCTION: 0x0057F630
void GraphicsStructures::MeshChunkXMLBuilder::SetName(const ECBase::ECString &name)
{
    this->name = name;
}
