// The original translation unit of the object 0x00587F90..0x00588960 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/TransformBuilder.h"

__forceinline void StoreVector(float *out, const float &x, const float &y, const float &z)
{
    __declspec(align(16)) Math::Vector4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    *(__m128 *)out = *(__m128 *)&v;
}

#include <ctype.h>
#include "WideStringStream.h"

// out of line in the exe (0x004D29A0)
template __declspec(noinline) std::wistream &std::wistream::get(wchar_t &ch);

#include <stddef.h>

namespace
{
typedef GraphicsStructures::TransformBuilder StdLayoutClass0;

typedef char StdOffset0_TransformBuilder_data[offsetof(StdLayoutClass0, TransformBuilder_data) == 0x10 ? 1 : -1];

typedef char StdOffset0_flagA[offsetof(StdLayoutClass0, flagA) == 0x20 ? 1 : -1];

typedef char StdOffset0_flagB[offsetof(StdLayoutClass0, flagB) == 0x21 ? 1 : -1];

typedef char StdOffset0_pad_0022[offsetof(StdLayoutClass0, pad_0022) == 0x22 ? 1 : -1];

typedef char StdOffset0_rot[offsetof(StdLayoutClass0, rot) == 0x70 ? 1 : -1];

typedef char StdOffset0_vec[offsetof(StdLayoutClass0, vec) == 0x80 ? 1 : -1];

} // namespace

#include "Gff4/StructReader.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/ValueRef.h"
#include <string>
#include <intrin.h>
#include <xmmintrin.h>

typedef std::wstring WideString;

namespace Gff4
{
__declspec(noinline) void *ReadStringPtrAt(void *base, int offset);

__declspec(noinline) float ReadFloat(void *base, int fieldOffset);

} // namespace Gff4

#include "GraphicsStructures/MaterialObjectInstancePropertiesBuilder.h"
#include "Graphics/MaterialObject.h"

extern "C" int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

namespace GraphicsStructures
{
struct AttrMap
{
    typedef stdext::hash_map<std::wstring, std::wstring> Entries;
    Entries entries;
    std::wstring unk28;
    std::wstring unk44;
};

} // namespace GraphicsStructures

using GraphicsStructures::AttrMap;

struct AttrIterator
{
    AttrMap::Entries::const_iterator it;
    bool more;
};

typedef std::list<AttrMap::Entries::value_type> AttrList;

template <class Node> static __forceinline AttrList::const_iterator First(Node *head, const AttrList *list)
{
    // This is the embedded list of the attribute map already read by the caller.
    __assume(list != 0);
    Node *first = *(Node **)head;
    return AttrList::const_iterator(first, list);
}

static __forceinline void *MakeMaterial(void *p)
{
    void *materialObject;
    if (p == 0)
        materialObject = 0;
    else
        materialObject = new Graphics::MaterialObject(p);
    return materialObject;
}

// Kept first. FUN_00588A60 (0x00588A60) passes VertexElement's constructor to the array-new helper, and
// VC8 orders two of its loads by that constructor's declaration number: it has to be 24..63 modulo 64.
// With nothing before this line it is always 32, whatever the other headers declare.
#include "GraphicsStructures/VertexElement.h"
#include "GraphicsStructures/MorphNodeXMLBuilder.h"
#include "GraphicsStructures/Morph.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "dao_vc8_intrin.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"

template <> inline ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder *>::~ECDynArray()
{
}

template __declspec(noinline) void std::vector<GraphicsStructures::StreamDataXMLBuilder *>::_Tidy() throw();

extern "C" int __cdecl _wcsicmp(const wchar_t *, const wchar_t *);

extern GraphicsStructures::StreamDataXMLBuilder *DAT_00c32358;

extern ECBase::ECString g_morphNameAttribute;

static __forceinline GraphicsStructures::StreamDataXMLBuilder **LookupStream(
    ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder *> &arr, unsigned int i)
{
    if (i < arr.InlineSize())
        return &arr.CheckedAt(i);
    return &arr.s_default;
}

// From
// src/Rendering/0x00587F90_GraphicsStructures_TransformBuilder_ApplyToMatrix.cpp
// FUNCTION: 0x00587F90
void GraphicsStructures::TransformBuilder::ApplyToMatrix(float *matrix, float *quatOut, float *vec4Out, float *vec)
{
    if (flagA)
    {
        __declspec(align(16)) volatile Math::Vector4f values;
        unsigned n = size();
        for (unsigned i = 0; i < n; ++i)
            (&values.x)[i] = TransformBuilder_data[i];
        Math::VectorUA4f q((const void *)&values.x);
        quatOut[0] = q.x;
        quatOut[1] = q.y;
        quatOut[2] = q.z;
        quatOut[3] = q.w;
        __declspec(align(16)) Math::Vector4f m[4];
        Math::Matrix4x4f::FromQuaternion(&m[0].x, &q.x);
        for (unsigned i = 0; i < 4; ++i)
            for (unsigned j = 0; j < 3; ++j)
            {
                if (i == j)
                    matrix[i * 4 + j] *= (&m[0].x)[i * 4 + j];
                else
                    matrix[i * 4 + j] = (&m[0].x)[i * 4 + j];
            }
    }
    else if (flagB)
    {
        matrix[0] *= TransformBuilder_data[0];
        (volatile float &)matrix[5] *= TransformBuilder_data[0];
        (volatile float &)matrix[10] *= TransformBuilder_data[0];
        StoreVector(vec, TransformBuilder_data[0], TransformBuilder_data[0], TransformBuilder_data[0]);
    }
    else
    {
        matrix[3] = TransformBuilder_data[0];
        matrix[7] = TransformBuilder_data[1];
        matrix[11] = TransformBuilder_data[2];
        StoreVector(vec4Out, TransformBuilder_data[0], TransformBuilder_data[1], TransformBuilder_data[2]);
    }
}

// The executable calls the VC8 string copy constructor out of line.
#pragma inline_depth(0)
#pragma inline_depth()

// From src/Resources/0x00588290_Gff4_StructReader_ReadFloatVector3ById.cpp
// FUNCTION: 0x00588290
void *Gff4::StructReader::ReadFloatVector3ById(void *outVector3, int fieldId, const float *defaultValue)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    ReadFloatVector3(outVector3, GetTemplateView(&buf)->FindFieldById(fieldId), defaultValue);
    return outVector3;
}

// From
// src/Rendering/0x005882D0_GraphicsStructures_MaterialObjectInstancePropertiesBuilder_StartChildElement.cpp
// FUNCTION: 0x005882D0
void *GraphicsStructures::MaterialObjectInstancePropertiesBuilder::StartChildElement(const wchar_t *name,
                                                                                     void *attributeMap)
{
    if (pad[0] != 0)
    {
        AttrMap *map = (AttrMap *)attributeMap;
        const wchar_t **list = new const wchar_t *[map->entries.size() * 2 + 1];
        list[map->entries.size() * 2] = 0;
        AttrIterator state;
        if (!map->entries.empty())
        {
            state.it = First(map->entries.end()._Mynode(), (const AttrList *)((const char *)map + 4));
            state.more = true;
            const wchar_t **output = list;
            do
            {
                output[0] = (state.more ? state.it->first : map->unk28).c_str();
                output[1] = (state.more ? state.it->second : map->unk44).c_str();
                if (state.more)
                {
                    ++state.it;
                    if (state.it == map->entries.end())
                        state.more = false;
                }
                output += 2;
            } while (state.more);
        }
        builder.StartElement((unsigned short *)name, (unsigned short **)list);
        delete[] list;
    }
    return this;
}

// From
// src/Rendering/0x00588410_GraphicsStructures_MorphNodeXMLBuilder_MorphNodeXMLBuilder.cpp
// FUNCTION: 0x00588410
GraphicsStructures::MorphNodeXMLBuilder::~MorphNodeXMLBuilder()
{
    reinterpret_cast<ECBase::ECDynArray<void *> &>(list).DestroyAll(false);
}

// From
// src/Rendering/0x00588490_GraphicsStructures_MorphNodeXMLBuilder_EndChildElement.cpp
// FUNCTION: 0x00588490
bool GraphicsStructures::MorphNodeXMLBuilder::EndChildElement(const wchar_t *name, void *child, bool *done)
{
    if (_wcsicmp(name, L"Data") == 0)
    {
        StreamDataXMLBuilder *sb = static_cast<StreamDataXMLBuilder *>((XMLParser3000::XMLNodeBuilder *)child);
        bool flag = sb->isEmpty;
        unsigned int obj = (unsigned int)sb;
        if (!flag && sb->HasSemantic())
        {
            reinterpret_cast<std::vector<unsigned int> &>(list).push_back(obj);
            *done = false;
        }
        else
        {
            *done = true;
        }
        StreamDataXMLBuilder::ClearFullPrecisionPositions();
        return true;
    }
    if (_wcsicmp(name, L"Translation") == 0)
    {
        float pad50[16];
        __declspec(align(16)) float pad60[4];
        Vec4 t;
        t.x = 0.0f;
        t.y = 0.0f;
        t.z = 0.0f;
        float pad70[4];
        ((TransformBuilder *)child)->ApplyToMatrix(pad50, pad60, (float *)&t, pad70);
        nodeInfo.translation.x = t.x;
        nodeInfo.translation.y = t.y;
        nodeInfo.translation.z = t.z;
        *done = true;
        return true;
    }
    if (_wcsicmp(name, L"MaterialObjectParameters") == 0)
    {
        nodeInfo.material = (Graphics::MaterialObject *)((MaterialObjectInstancePropertiesBuilder *)child)->pad[0];
        *done = true;
        return true;
    }
    return false;
}

// From
// src/Rendering/0x005885B0_GraphicsStructures_MorphNodeXMLBuilder_EndElement.cpp
// FUNCTION: 0x005885B0
void GraphicsStructures::MorphNodeXMLBuilder::EndElement(const wchar_t *unused)
{
    if (list.InlineSize() == 0 || owner == 0)
    {
        flag64 = true;
        return;
    }
    unsigned int n = list.InlineSize();
    VertexElement *p = new VertexElement[n + 1];
    nodeInfo.vertexDeclaration = p;
    if (p == 0)
    {
        list.DestroyAll(false);
        nodeInfo.Release(owner);
        return;
    }
    nodeInfo.vertexCount = (*(StreamDataXMLBuilder **)list.At(0))->GetElementCount();
    int total = 0;
    unsigned int i = 0;
    for (; i < list.InlineSize(); ++i)
    {
        StreamDataXMLBuilder *s = *LookupStream(list, i);
        if (s->GetElementCount() != nodeInfo.vertexCount)
        {
            list.DestroyAll(false);
            nodeInfo.Release(owner);
            return;
        }
        nodeInfo.vertexDeclaration[i].stream = 0;
        nodeInfo.vertexDeclaration[i].offset = total;
        total += s->GetStride();
        nodeInfo.vertexDeclaration[i].type = s->GetDataType();
        nodeInfo.vertexDeclaration[i].usage = s->GetUsage();
        nodeInfo.vertexDeclaration[i].usageIndex = 0;
        nodeInfo.vertexDeclaration[i].method = 0;
    }
    nodeInfo.vertexDeclaration[i].stream = -1;
    {
        int bytes = nodeInfo.vertexCount * total;
        void *data = ::operator new((unsigned int)bytes);
        if (data == 0)
        {
            list.DestroyAll(false);
            nodeInfo.Release(owner);
            return;
        }
        unsigned int j = 0;
        for (; j < list.InlineSize(); ++j)
        {
            StreamDataXMLBuilder *s = *LookupStream(list, j);
            int k = 0;
            int cnt = s->GetElementCount();
            if (0 < cnt)
            {
                int dst = 0;
                do
                {
                    int offset = s->GetStride() * k;
                    memcpy((char *)data + nodeInfo.vertexDeclaration[j].offset + dst,
                           (char *)s->GetColumnCount() + offset, s->GetStride());
                    ++k;
                    dst += total;
                } while (k < s->GetElementCount());
            }
        }
        static_cast<Graphics::VertexRenderStream *volatile &>(nodeInfo.vertexStream) =
            owner->CreateVertexStream(data, (unsigned int)bytes, 2, 1, false, false);
        flag64 = true;
        ::operator delete(data);
        list.DestroyAll(false);
        return;
    }
}

// From
// src/Rendering/0x005888A0_GraphicsStructures_MorphNodeXMLBuilder_MorphNodeXMLBuilder.cpp
// FUNCTION: 0x005888A0
GraphicsStructures::MorphNodeXMLBuilder::MorphNodeXMLBuilder(void *owner) : list(0)
{
    this->owner = (Graphics::GraphicsDriver *)owner;
    flag64 = false;
}

// Keep the standalone getter visible so VC8 can reuse the fallback slot between fields.
inline __declspec(noinline) void *Gff4::StructReader::ReadStringPtr(void *field, void *fallback)
{
    if (field)
    {
        unsigned int imageWords[2];
        Gff4::ImageHeader *header = reinterpret_cast<Gff4::ImageHeader *>(*GetQword_0x0(imageWords));
        char *base = reinterpret_cast<char *>(header) + header->dataBase;
        return Gff4::ReadStringPtrAt(base, (dataPtr + static_cast<Gff4::Field *>(field)->unk08) - base);
    }
    return *static_cast<void **>(fallback);
}

template <> inline ECBase::ECDynArray<Math::VectorUA4f>::~ECDynArray()
{
}

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements);

}

static __forceinline const wchar_t *ReadNodeString(Gff4::StructReader *reader, unsigned int id, const wchar_t *fallback)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return static_cast<const wchar_t *>(reader->ReadStringPtr(field, &fallback));
}

static __forceinline unsigned int ReadNodeDword(Gff4::StructReader *reader, unsigned int id, unsigned int fallback)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadDword(field, &fallback);
}

static __forceinline float ReadNodeFloat(Gff4::StructReader *reader, unsigned int id, float fallback)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadFloat(field, &fallback);
}

static __forceinline void ReadNodeList(Gff4::StructReader *reader, Gff4::ListReader *list, unsigned int id)
{
    Gff4::TemplateView view;
    reader->ReadList(list, reader->GetTemplateView(&view)->FindFieldById(id));
}

static __forceinline void ReadNodeListPointer(Gff4::StructReader *reader, Gff4::StructReader::ListPointer *list,
                                              unsigned int id)
{
    Gff4::TemplateView view;
    reader->MakeListReader(list, reader->GetTemplateView(&view)->FindFieldById(id));
}

static __forceinline unsigned int ListCount(const Gff4::ListReader &list)
{
    return list.first ? *list.first : 0;
}

static __forceinline unsigned int ListCountAt(const char *data, unsigned int offset)
{
    return data && offset != ~0u ? *reinterpret_cast<const unsigned int *>(data + offset) : 0;
}

static __forceinline Vector3 ReadNodeTranslation(Gff4::StructReader *reader, unsigned int id)
{
    Vector3 result;
    Math::Vector4f zero(0.0f, 0.0f, 0.0f);
    Gff4::TemplateView view;
    reader->ReadFloatVector3(&result, reader->GetTemplateView(&view)->FindFieldById(id), &zero.x);
    return result;
}

static __forceinline void AssignReadTranslation(Vector3 &out, const Vector3 &value)
{
    out.x = value.x;
    out.y = value.y;
    out.z = value.z;
}

// From
// src/Rendering/0x005892C0_GraphicsStructures_MorphNodeXMLBuilder_StartChildElement.cpp
// FUNCTION: 0x005892C0
void *GraphicsStructures::MorphNodeXMLBuilder::StartChildElement(const wchar_t *name, void *attributeMap)
{
    XMLParser3000::XMLNodeBuilder *obj = 0;
    if (_wcsicmp(name, L"Data") == 0)
    {
        StreamDataXMLBuilder::SetFullPrecisionPositions(true);
        StreamDataXMLBuilder *b = new StreamDataXMLBuilder(attributeMap);
        if (b)
            obj = b;
        if (!obj)
            return 0;
        obj->ReadAttributes((stdext::hash_map<std::wstring, std::wstring> *)attributeMap);
        return obj;
    }
    if (_wcsicmp(name, L"Translation") == 0)
    {
        obj = new TransformBuilder(false, false);
        if (!obj)
            return 0;
        obj->ReadAttributes((stdext::hash_map<std::wstring, std::wstring> *)attributeMap);
    }
    else if (_wcsicmp(name, L"MaterialObjectParameters") == 0)
    {
        obj = new MaterialObjectInstancePropertiesBuilder(owner);
        if (!obj)
            return 0;
        obj->ReadAttributes((stdext::hash_map<std::wstring, std::wstring> *)attributeMap);
    }
    return obj;
}

// From
// src/Rendering/0x00589C90_GraphicsStructures_MorphNodeXMLBuilder_ReadAttributes.cpp
// FUNCTION: 0x00589C90
void GraphicsStructures::MorphNodeXMLBuilder::ReadAttributes(void *attributeMap)
{
    morphName = (*static_cast<stdext::hash_map<std::wstring, ECBase::ECString> *>(attributeMap))[*(const std::wstring *)&g_morphNameAttribute];
}

// folded in the exe with Stub::GetAddress_0x10 (0x00818630)
GraphicsStructures::Morph::NodeInfo * GraphicsStructures::MorphNodeXMLBuilder::vf18()
{
    return &nodeInfo;
}
