// MorphBuilderXML.cpp: the original translation unit 0x00587D50..0x00589CAF (tools/tu_map.py),
// functions in exe order (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/TransformBuilder.h"
#include <ctype.h>
#include "WideStringStream.h"
#include <stddef.h>
#include "GraphicsStructures/VertexElement.h"
#include "GraphicsStructures/MorphBuilderXML.h"
#include "GraphicsStructures/MorphPartXMLBuilder.h"
#include "GraphicsStructures/MorphNodeXMLBuilder.h"
#include "GraphicsStructures/MaterialObjectInstancePropertiesBuilder.h"
#include "GraphicsStructures/Morph.h"
#include "Resources.h"
#include "Gff4/Field.h"
#include "Gff4/FlatFile.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Gff4/ValueRef.h"
#include <string>
#include "dao_vc8_intrin.h"
#include <xmmintrin.h>
#include "Graphics/MaterialObject.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
namespace XMLParser3000 { class XMLNodeBuilder; }
namespace Graphics { class GraphicsDriver; }

inline void StoreVector(float *out, const float &x, const float &y, const float &z)
{
    __declspec(align(16)) Math::Vector4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    *(__m128 *)out = v.v;
}

// out of line in the exe (0x004D29A0)
template __declspec(noinline) std::wistream &std::wistream::get(wchar_t &ch);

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

typedef std::wstring WideString;

namespace Gff4
{
__declspec(noinline) const wchar_t *ReadStringPtrAt(void *base, int offset);
__declspec(noinline) float ReadFloat(void *base, int fieldOffset);
} // namespace Gff4

extern "C" int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

namespace GraphicsStructures
{
struct AttrMap
{
    typedef stdext::hash_map<std::wstring, std::wstring> Entries;
    Entries entries;
    std::wstring defaultKey;
    std::wstring defaultValue;
};
unsigned int __cdecl GetVertexStride(VertexElement *elements);
} // namespace GraphicsStructures

using GraphicsStructures::AttrMap;

struct AttrIterator
{
    AttrMap::Entries::const_iterator it;
    bool more;
};

typedef std::list<AttrMap::Entries::value_type> AttrList;

template <class Node> static inline AttrList::const_iterator First(Node *head, const AttrList *list)
{
    // This is the embedded list of the attribute map already read by the caller.
    __assume(list != 0);
    Node *first = *(Node **)head;
    return AttrList::const_iterator(first, list);
}

typedef stdext::hash_map<ECBase::ECString, GraphicsStructures::Morph::NodeInfo> MorphNodeMap;



// The exe's 0x005066E0 (the string maps' key test, one body for every value type): `!empty() && find != end`.
template <> __declspec(noinline) MorphNodeMap::size_type MorphNodeMap::_Mybase::count(const ECBase::ECString &key) const
{
    return !empty() && const_cast<_Hash *>(this)->find(key) != end();
}

extern GraphicsStructures::StreamDataXMLBuilder *DAT_00c32358;

ECBase::ECString g_morphBuilderMorExtension(L".mor");

ECBase::ECString g_morphNameAttribute(L"Name");

static inline GraphicsStructures::StreamDataXMLBuilder **LookupStream(
    ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder *> &arr, unsigned int i)
{
    if (i < arr.InlineSize())
        return &arr.CheckedAt(i);
    return &arr.s_default;
}

static __forceinline Graphics::MaterialObject *MakeMaterial(Graphics::GraphicsDriver *p)
{
    Graphics::MaterialObject *materialObject;
    if (p == 0)
        materialObject = 0;
    else
        materialObject = new Graphics::MaterialObject(p);
    return materialObject;
}

// FUNCTION: 0x005567E0 ECBase::ECDynArray<float>::Clear

// From
// src/Rendering/0x00587BD0_GraphicsStructures_MorphBuilderXML_MorphBuilderXML.cpp
// FUNCTION: 0x00587BD0
GraphicsStructures::MorphBuilderXML::MorphBuilderXML(Graphics::GraphicsDriver *owner) : morph(0), owner(owner), unk18(0)
{
}

// From
// src/Rendering/0x00587C00_GraphicsStructures_MorphBuilderXML_MorphBuilderXML.cpp
// FUNCTION: 0x00587C00
GraphicsStructures::MorphBuilderXML::~MorphBuilderXML()
{
    morph = 0;
    unk18 = 0;
}

// From
// src/Rendering/0x00587C20_GraphicsStructures_MorphBuilderXML_TakeMorph.cpp
// FUNCTION: 0x00587C20
void *GraphicsStructures::MorphBuilderXML::TakeMorph()
{
    void *p = morph;
    morph = 0;
    unk18 = 0;
    return p;
}

// From
// src/Rendering/0x00587C30_GraphicsStructures_MaterialObjectInstancePropertiesBuilder_MaterialObjectInstanc.cpp
// FUNCTION: 0x00587C30
GraphicsStructures::MaterialObjectInstancePropertiesBuilder::MaterialObjectInstancePropertiesBuilder(
    Graphics::GraphicsDriver *makeMaterialObject)
    : builder((void *)0, (materialObject = MakeMaterial(makeMaterialObject)))
{
}

// From
// src/Rendering/0x00587CD0_GraphicsStructures_MaterialObjectInstancePropertiesBuilder_ReadAttributes.cpp
// FUNCTION: 0x00587CD0
void GraphicsStructures::MaterialObjectInstancePropertiesBuilder::ReadAttributes(AttrList *attributeMap)
{
    StartChildElement(L"MaterialObject", attributeMap);
}

// From
// src/Rendering/0x00587CF0_GraphicsStructures_MaterialObjectInstancePropertiesBuilder_EndElement.cpp
// FUNCTION: 0x00587CF0
void GraphicsStructures::MaterialObjectInstancePropertiesBuilder::EndElement(const wchar_t *name)
{
    if (materialObject != 0)
    {
        if (_wcsicmp(name, L"MaterialObjectParameters") == 0)
        {
            builder.EndElement((unsigned short *)L"MaterialObject");
            return;
        }
        builder.EndElement((unsigned short *)name);
    }
}

// From src/Resources/0x00587D30_Gff4_ListReader_IsValid.cpp
// FUNCTION: 0x00587D30
int Gff4::ListReader::IsValid()
{
    if (listAddress != 0 && imageAddress != -1)
    {
        return 1;
    }
    return 0;
}

// From
// src/Rendering/0x00587D50_GraphicsStructures_MorphPartXMLBuilder_MorphPartXMLBuilder.cpp
// FUNCTION: 0x00587D50
GraphicsStructures::MorphPartXMLBuilder::MorphPartXMLBuilder()
{
}

// From
// src/Rendering/0x00587DB0_GraphicsStructures_MorphPartXMLBuilder_MorphPartXMLBuilder.cpp
// FUNCTION: 0x00587DB0
GraphicsStructures::MorphPartXMLBuilder::~MorphPartXMLBuilder()
{
}

// From
// src/Rendering/0x00587E30_GraphicsStructures_MaterialObjectInstancePropertiesBuilder_MaterialObjectInstanc.cpp
// FUNCTION: 0x00587E30
GraphicsStructures::MaterialObjectInstancePropertiesBuilder::~MaterialObjectInstancePropertiesBuilder()
{
}

// FUNCTION: 0x00587ED0 ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder* >::At

namespace Gff4
{
// FUNCTION: 0x00587F00
inline __declspec(noinline) float *CopyFloatVector3(float *__restrict dst, const char *base, int offset)
{
    const char *b = base;
    dst[0] = *(const float *)(b + offset);
    dst[1] = *(const float *)(b + offset + 4);
    dst[2] = *(const float *)(b + offset + 8);
    return dst;
}
} // namespace Gff4

// From src/Resources/0x00587F20_Gff4_StructReader_ReadFloatVector3.cpp
// FUNCTION: 0x00587F20
inline __declspec(noinline) Math::Vector4f *Gff4::StructReader::ReadFloatVector3(Math::Vector4f *outVector3,
                                                                                 const Field *valueRef,
                                                                                 const float *defaultValue)
{
    if (valueRef != 0)
    {
        Gff4::ImageView local;
        Gff4::FileHeader *header = GetQword_0x0(&local)->data;
        int base = (int)header + header->dataOffset;
        int offset = (int)dataPtr + valueRef->offset - base;
        CopyFloatVector3(&outVector3->x, (const void *)base, offset);
        return outVector3;
    }
    outVector3->x = defaultValue[0];
    outVector3->y = defaultValue[1];
    outVector3->z = defaultValue[2];
    return outVector3;
}

// Kept: the exe's shape is plain definitions, but src/World/CRoom.cpp still defines inline COMDAT copies of the same
// signatures, so strong definitions would be duplicate symbols.
void dao_emit_MorphPartXMLBuilder_comdats(Gff4::StructReader *r, Math::Vector4f *out, const Gff4::Field *vref, const float *def)
{
    r->ReadFloatVector3(out, vref, def);
}

// From
// src/Rendering/0x00587F90_GraphicsStructures_TransformBuilder_ApplyToMatrix.cpp
// FUNCTION: 0x00587F90
void GraphicsStructures::TransformBuilder::ApplyToMatrix(float *matrix, float *quatOut, float *vec4Out, float *vec)
{
    if (flagA)
    {
        __declspec(align(16)) Math::Vector4f values;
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
        (float &)matrix[5] *= TransformBuilder_data[0];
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

// From src/Resources/0x00588290_Gff4_StructReader_ReadFloatVector3ById.cpp
// FUNCTION: 0x00588290
inline __declspec(noinline) Math::Vector4f *Gff4::StructReader::ReadFloatVector3ById(Math::Vector4f *outVector3,
                                                                                     int fieldId,
                                                                                     const float *defaultValue)
{
    Gff4::TemplateView buf;
    ReadFloatVector3(outVector3, GetTemplateView(&buf)->FindFieldById(fieldId), defaultValue);
    return outVector3;
}

// Kept: the exe's shape is a plain definition, but src/World/CRoom.cpp still defines an inline COMDAT copy of the
// same signature, so a strong definition would be a duplicate symbol.
extern __declspec(selectany) Math::Vector4f *(Gff4::StructReader::*const g_emit_StructReader_ReadFloatVector3ById)(
    Math::Vector4f *, int, const float *) = &Gff4::StructReader::ReadFloatVector3ById;

// From
// src/Rendering/0x005882D0_GraphicsStructures_MaterialObjectInstancePropertiesBuilder_StartChildElement.cpp
// FUNCTION: 0x005882D0
void *GraphicsStructures::MaterialObjectInstancePropertiesBuilder::StartChildElement(const wchar_t *name,
                                                                                     AttrList *attributeMap)
{
    if (materialObject != 0)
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
                output[0] = (state.more ? state.it->first : map->defaultKey).c_str();
                output[1] = (state.more ? state.it->second : map->defaultValue).c_str();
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
bool GraphicsStructures::MorphNodeXMLBuilder::EndChildElement(const wchar_t *name, XMLParser3000::XMLNodeBuilder *child, bool *done)
{
    if (_wcsicmp(name, L"Data") == 0)
    {
        StreamDataXMLBuilder *sb = static_cast<StreamDataXMLBuilder *>(child);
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
        nodeInfo.material =
            ((MaterialObjectInstancePropertiesBuilder *)child)->materialObject;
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
    nodeInfo.vertexCount = (*list.At(0))->GetElementCount();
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
        static_cast<Graphics::VertexRenderStream *&>(nodeInfo.vertexStream) =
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
GraphicsStructures::MorphNodeXMLBuilder::MorphNodeXMLBuilder(Graphics::GraphicsDriver *owner) : list(0)
{
    this->owner = owner;
    flag64 = false;
}

// folded in the exe with Stub::GetAddress_0x10 (0x00818630)
GraphicsStructures::Morph::NodeInfo *GraphicsStructures::MorphNodeXMLBuilder::vf18()
{
    return &nodeInfo;
}

// From
// src/Rendering/0x00588960_GraphicsStructures_TransformBuilder_TransformBuilder.cpp
// FUNCTION: 0x00588960
GraphicsStructures::TransformBuilder::TransformBuilder(bool a, bool b)
    : XMLParser3000::XMLNodeBuilder(), TransformBuilder_data(0), flagA(a), flagB(b)
{
}

// From
// src/Rendering/0x005889F0_GraphicsStructures_TransformBuilder_TransformBuilder.cpp
// FUNCTION: 0x005889F0
GraphicsStructures::TransformBuilder::~TransformBuilder()
{
    TransformBuilder_data.Clear(false);
}

// Keep the standalone getter visible so VC8 can reuse the fallback slot between fields.
inline __declspec(noinline) const wchar_t *Gff4::StructReader::ReadStringPtr(Field *field, void *fallback)
{
    if (field)
    {
        Gff4::ImageView imageWords;
        Gff4::FileHeader *header = GetQword_0x0(&imageWords)->data;
        char *base = reinterpret_cast<char *>(header) + header->dataOffset;
        return Gff4::ReadStringPtrAt(base, (dataPtr + field->offset) - base);
    }
    return *static_cast<const wchar_t **>(fallback);
}

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements);

}

static inline const wchar_t *ReadNodeString(Gff4::StructReader *reader, unsigned int id, const wchar_t *fallback)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadStringPtr(field, &fallback);
}

static inline unsigned int ReadNodeDword(Gff4::StructReader *reader, unsigned int id, unsigned int fallback)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadDword(field, &fallback);
}

static inline float ReadNodeFloat(Gff4::StructReader *reader, unsigned int id, float fallback)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadFloat(field, &fallback);
}

static inline void ReadNodeList(Gff4::StructReader *reader, Gff4::ListReader *list, unsigned int id)
{
    Gff4::TemplateView view;
    reader->ReadList(list, reader->GetTemplateView(&view)->FindFieldById(id));
}

static inline void ReadNodeListPointer(Gff4::StructReader *reader, Gff4::StructReader::ListPointer *list,
                                              unsigned int id)
{
    Gff4::TemplateView view;
    reader->MakeListReader(list, reader->GetTemplateView(&view)->FindFieldById(id));
}

static inline unsigned int ListCount(const Gff4::ListReader &list)
{
    return list.first ? *list.first : 0;
}

static __forceinline unsigned int ListCountAt(const char *data, unsigned int offset)
{
    return data && offset != ~0u ? *reinterpret_cast<const unsigned int *>(data + offset) : 0;
}

static inline Vector3 ReadNodeTranslation(Gff4::StructReader *reader, unsigned int id)
{
    Math::Vector4f read;
    Math::Vector4f zero(0.0f, 0.0f, 0.0f);
    Gff4::TemplateView view;
    reader->ReadFloatVector3(&read, reader->GetTemplateView(&view)->FindFieldById(id), &zero.x);
    Vector3 result;
    result.x = read.x;
    result.y = read.y;
    result.z = read.z;
    return result;
}

static inline void AssignReadTranslation(Vector3 &out, const Vector3 &value)
{
    out.x = value.x;
    out.y = value.y;
    out.z = value.z;
}

// NONMATCHING: 3 bytes differ; declaration-count tie listed in dev/decl-count-flaky.txt (two independent stack loads edx/eax after GetListReaderById swap, and the commutative lea operands follow)
// FUNCTION: 0x00588A60
bool GraphicsStructures::MorphNodeXMLBuilder::ReadNode(Gff4::StructReader *reader)
{
    morphName.Assign(ReadNodeString(reader, 2, 0));
    AssignReadTranslation(nodeInfo.translation, ReadNodeTranslation(reader, 4));

    if (owner)
    {
        nodeInfo.vertexCount = ReadNodeDword(reader, 0x1f4d, 0u);
        if (nodeInfo.vertexCount > 0)
        {
            nodeInfo.vertexDeclaration = new VertexElement[2];
            if (!nodeInfo.vertexDeclaration)
            {
                nodeInfo.Release(owner);
                return false;
            }
            nodeInfo.vertexDeclaration[0].stream = 0;
            nodeInfo.vertexDeclaration[0].offset = 0;
            nodeInfo.vertexDeclaration[0].type = 3;
            nodeInfo.vertexDeclaration[0].usage = 0;
            nodeInfo.vertexDeclaration[0].usageIndex = 0;
            nodeInfo.vertexDeclaration[0].method = 0;
            nodeInfo.vertexDeclaration[1].stream = -1;

            unsigned stride = GetVertexStride(nodeInfo.vertexDeclaration);
            unsigned size = nodeInfo.vertexCount;
            size *= stride;
            Gff4::StructReader::ListPointer data;
            reader->GetListReaderById(&data, 0x1f58);
            void *bytes = data.data + data.offset + sizeof(unsigned);
            nodeInfo.vertexStream = owner->CreateVertexStream(bytes, size, 2, 1, false, false);
            flag64 = true;
        }

        Gff4::ListReader textures, floats, vectors;
        ReadNodeList(reader, &textures, 0x59dc);
        ReadNodeList(reader, &vectors, 0x59dd);
        ReadNodeList(reader, &floats, 0x59de);

        if (ListCount(textures) > 0 || ListCount(vectors) > 0 || ListCount(floats) > 0)
        {
            nodeInfo.material = new Graphics::MaterialObject(owner);
            for (unsigned i = 0; i < ListCount(floats); ++i)
            {
                ECBase::ECString key(ReadNodeString(&floats.GetStructElement(i), 2, 0));
                float value = ReadNodeFloat(&floats.GetStructElement(i), 0x59df, 0.0f);
                nodeInfo.material->SetFloatParameter(&key, value);
            }

            for (unsigned i = 0; i < ListCount(vectors); ++i)
            {
                ECBase::ECString key(ReadNodeString(&vectors.GetStructElement(i), 2, 0));
                Gff4::StructReader::ListPointer data;
                ReadNodeListPointer(&vectors.GetStructElement(i), &data, 0x11);
                char *base = data.data;
                if (base && data.offset != ~0u && ListCountAt(base, data.offset) > 0)
                {
                    ECBase::ECDynArray<Math::VectorUA4f> values(0);
                    unsigned byteOffset = data.offset;
                    unsigned j = 0;
                    byteOffset += sizeof(unsigned);
                    for (; j < (_ReadBarrier(), __assume(data.offset != ~0u), ListCountAt(base, data.offset));
                         ++j, byteOffset += sizeof(Math::Vector4f))
                    {
                        Math::Vector4f vector;
                        Gff4::CopyFloatVector4At(&vector, base, byteOffset);
                        Math::VectorUA4f value(&vector);
                        values.push_back(value);
                    }

                    if ((__assume(data.offset != ~0u), ListCountAt(base, data.offset)) > 1)
                        nodeInfo.material->SetVector4ArrayParameter(&key, &values);
                    else
                        nodeInfo.material->SetVector4Parameter(&key, values[0]);
                }
            }

            for (unsigned i = 0; i < ListCount(textures); ++i)
            {
                ECBase::ECString key(ReadNodeString(&textures.GetStructElement(i), 2, 0));
                ECBase::ECString resourceName(ReadNodeString(&textures.GetStructElement(i), 0x59db, 0));
                if (resourceName.size())
                    nodeInfo.material->SetTextureParameterByName(&key, &resourceName);
            }
        }
    }
    return true;
}

// FUNCTION: 0x005890F0
void *GraphicsStructures::MorphBuilderXML::StartChildElement(const wchar_t *name, AttrList *attributeMap)
{
    if (_wcsicmp(name, L"Morph") == 0)
    {
        if (unk18 == 0)
        {
            unk18 = 1;
            ReadAttributes(attributeMap);
            return this;
        }
    }
    else if (_wcsicmp(name, L"Part") == 0)
    {
        if (unk18 == 1)
        {
            XMLParser3000::XMLNodeBuilder *p = new MorphPartXMLBuilder();
            p->ReadAttributes(attributeMap);
            p->ReadAttributes(attributeMap);
            return p;
        }
    }
    else if (_wcsicmp(name, L"TintFile") == 0)
    {
        if (unk18 == 1)
        {
            XMLParser3000::XMLNodeBuilder *p = new MorphPartXMLBuilder();
            p->ReadAttributes(attributeMap);
            p->ReadAttributes(attributeMap);
            return p;
        }
    }
    else if (_wcsicmp(name, L"MeshHierarchy") == 0 && unk18 == 1)
    {
        MorphNodeXMLBuilder *p = new MorphNodeXMLBuilder(owner);
        if (p == 0)
        {
            unk18 = 3;
            delete morph;
            morph = 0;
        }
        else
        {
            p->ReadAttributes(attributeMap);
            return p;
        }
    }
    return 0;
}

// FUNCTION: 0x005892C0
void *GraphicsStructures::MorphNodeXMLBuilder::StartChildElement(const wchar_t *name, AttrList *attributeMap)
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

// FUNCTION: 0x00589440
void GraphicsStructures::TransformBuilder::ParseFloatList()
{
    WideStringStream ss;
    wchar_t ch;
    float v;
    const wchar_t *savedText = (const wchar_t *)XMLNodeBuilder_data.buffer;
    ss.stream.clear();
    ss.stream << savedText;
    for (;;)
    {
        int d = iswdigit(ss.Peek());
        while (!d && (wchar_t)ss.Peek() != L'.' && (wchar_t)ss.Peek() != L'-' && !ss.AtEnd())
        {
            ss.stream.get(ch);
            d = iswdigit(ss.Peek());
        }
        if (ss.AtEnd() == 1)
            break;
        ss.stream >> v;
        TransformBuilder_data.push_back(v);
    }
}

namespace GraphicsStructures
{
static inline unsigned StringListCount(const Gff4::StructReader::ListPointer &list, const char *base)
{
    if (!base || list.offset == ~0u)
        return 0;
    unsigned result;
    memcpy(&result, base + list.offset, sizeof(result));
    return result;
}

static inline unsigned NodeListCount(const Gff4::ListReader &list)
{
    return list.first ? *list.first : 0u;
}

static inline int MorphListOffset(const Gff4::StructReader &reader, const Gff4::Field &field)
{
    int offset;
    memcpy(&offset, reader.dataPtr + field.offset, sizeof(offset));
    return offset;
}

static inline void InitMorphNodeList(Gff4::ListReader &list, const Gff4::StructReader &reader,
                                            const Gff4::Field *field)
{
    if (!field || MorphListOffset(reader, *field) == -1)
    {
        list.base = 0;
        list.imageAddress = 0;
        list.imageSize = 0;
        list.elementType = ~0u;
    }
    else
    {
        const int offset = MorphListOffset(reader, *field);
        const unsigned type = static_cast<unsigned short>(field->typeWord);
        list.base = reinterpret_cast<char *>(reader.image) + offset + reader.image->dataOffset;
        list.imageAddress = reinterpret_cast<unsigned int>(reader.image);
        list.imageSize = reader.imageSize;
        list.elementType = type;
    }
}

// These two inlined calls preserve VC8's string-temporary layout and push_back
// argument order in both name-list loops.
static inline void AppendMorphEntry(ECBase::ECDynArray<ECBase::ECString> &names, const ECBase::ECString &name)
{
    names.push_back(name);
}

static __forceinline void AppendMorphName(Morph *const &morph, ECBase::ECString name, bool tint)
{
    const ECBase::ECString &entry = name;
    if (tint)
        AppendMorphEntry(morph->tintFileNames, entry);
    else
        AppendMorphEntry(morph->partNames, entry);
}

static inline Morph::NodeInfo &GetMorphNode(MorphNodeMap &nodes, const ECBase::ECString &name)
{
    return nodes[name];
}

// FUNCTION: 0x005895D0
bool MorphBuilderXML::Load(const Gff4::ImageView *source)
{
    Gff4::ImageView *image = const_cast<Gff4::ImageView *>(source);
    unsigned int count = 0;
    bool ok;
    if (!image->IsValid())
        return false;

    morph = new Morph(owner);
    if (!morph)
        return false;

    {
        Gff4::ListReader list;
        Gff4::StructReader::ListPointer names;
        Gff4::StructReader root;
        image->GetRootStructReader(&root);
        names.data = 0;
        Gff4::Field *field = root.GetTemplateView().FindFieldById(2);
        const wchar_t *name = root.ReadStringPtr(field, &names.data);
        morph->name.Assign(name);
        unsigned int pos = morph->name.find(g_morphBuilderMorExtension, 0);
        if (pos != ~0u)
            morph->name = morph->name.Left(pos);

        field = root.GetTemplateView().FindFieldById(0x59d8);
        root.MakeListReader(&names, field);
        char *base = names.data;
        unsigned int offset = names.offset;
        unsigned int elementOffset = offset + sizeof(unsigned int);
        for (; count < StringListCount(names, base); ++count, elementOffset += sizeof(unsigned int))
        {
            const wchar_t *partName = Gff4::ReadStringPtrAt(base, elementOffset);
            AppendMorphName(morph, ECBase::ECString(partName), false);
        }

        field = root.GetTemplateView().FindFieldById(0x59d9);
        root.MakeListReader(&names, field);
        base = names.data;
        offset = names.offset;
        count = 0;
        elementOffset = offset + sizeof(unsigned int);
        for (; count < StringListCount(names, base); ++count, elementOffset += sizeof(unsigned int))
        {
            const wchar_t *tintName = Gff4::ReadStringPtrAt(base, elementOffset);
            AppendMorphName(morph, ECBase::ECString(tintName), true);
        }

        ok = true;
        field = root.GetTemplateView().FindFieldById(0x59da);
        InitMorphNodeList(list, root, field);
        for (count = 0; count < NodeListCount(list); ++count)
        {
            Gff4::StructReader reader = list.GetStructElement(count);
            MorphNodeXMLBuilder builder(owner);
            if (builder.ReadNode(&reader))
            {
                Morph::NodeInfo &node = GetMorphNode(morph->nodes.map, builder.morphName);
                node.translation.x = builder.nodeInfo.translation.x;
                node.translation.y = builder.nodeInfo.translation.y;
                node.translation.z = builder.nodeInfo.translation.z;
                node.vertexStream = builder.nodeInfo.vertexStream;
                node.vertexDeclaration = builder.nodeInfo.vertexDeclaration;
                node.vertexCount = builder.nodeInfo.vertexCount;
                node.hasVertexDeltas = builder.nodeInfo.hasVertexDeltas;
                node.material = builder.nodeInfo.material;
            }
            else
            {
                ok = false;
            }
        }
    }
    return ok;
}

} // namespace GraphicsStructures

// From
// src/Rendering/0x005899A0_GraphicsStructures_MorphBuilderXML_EndChildElement.cpp
// FUNCTION: 0x005899A0
bool GraphicsStructures::MorphBuilderXML::EndChildElement(const wchar_t *name, XMLParser3000::XMLNodeBuilder *child, bool *done)
{
    if (_wcsicmp(name, L"Morph") == 0)
    {
        *done = false;
        if (unk18 == 1)
        {
            unk18 = 2;
            return true;
        }
    }
    else
    {
        if (_wcsicmp(name, L"Part") == 0)
        {
            *done = true;
            MorphPartXMLBuilder *c = static_cast<MorphPartXMLBuilder *>(child);
            if (c->morphName.empty() || !morph->partNames.Contains(c->morphName))
            {
                morph->partNames.push_back(c->morphName);
            }
            return true;
        }
        if (_wcsicmp(name, L"TintFile") == 0)
        {
            *done = true;
            MorphPartXMLBuilder *c = static_cast<MorphPartXMLBuilder *>(child);
            morph->tintFileNames.push_back(c->morphName);
            return true;
        }
        if (_wcsicmp(name, L"MeshHierarchy") == 0)
        {
            *done = true;
            MorphNodeXMLBuilder *c = static_cast<MorphNodeXMLBuilder *>(child);
            if (c->flag64)
            {
                if (!(unsigned char)morph->nodes.map.count(c->morphName))
                {
                    MorphNodeMap *m = &morph->nodes.map;
                    Morph::NodeInfo &n = m->operator[](c->morphName);
                    Morph::NodeInfo *other = c->vf18();
                    n = *other;
                }
            }
            return true;
        }
    }
    return false;
}

// From
// src/Rendering/0x00589AD0_GraphicsStructures_TransformBuilder_EndElement.cpp
// FUNCTION: 0x00589AD0
void GraphicsStructures::TransformBuilder::EndElement(const wchar_t *name)
{
    if (_wcsicmp(name, L"Translation") != 0)
    {
        if (_wcsicmp(name, L"Rotation") != 0)
        {
            if (_wcsicmp(name, L"Scale") != 0)
            {
                return;
            }
        }
    }
    ParseFloatList();
}

// From src/Rendering/0x00589B20_GraphicsStructures_MorphBuilderXML_Load.cpp
// FUNCTION: 0x00589B20
bool GraphicsStructures::MorphBuilderXML::Load(const Resources *resourceHandle)
{
    const Resources *r = resourceHandle;
    if (r->resource == 0)
    {
        return false;
    }
    int size = const_cast<Resources *>(r)->Size();
    Gff4::ImageView src(const_cast<Resources *>(r)->Data(), size);
    return Load(&src);
}

// From
// src/Rendering/0x00589B70_GraphicsStructures_MorphBuilderXML_ReadAttributes.cpp
// FUNCTION: 0x00589B70
void GraphicsStructures::MorphBuilderXML::ReadAttributes(AttrList *attributeMap)
{
    morph = new GraphicsStructures::Morph(owner);
    if (morph == 0)
    {
        unk18 = 3;
        return;
    }
    MorphPartXMLBuilder::AttributeMap *attrs = static_cast<MorphPartXMLBuilder::AttributeMap *>(attributeMap);
    morph->name = (*attrs)[g_morphNameAttribute];
    unsigned int pos = morph->name.find(g_morphBuilderMorExtension, 0);
    if (pos != 0xffffffff)
    {
        morph->name = morph->name.Left(pos);
    }
}

// FUNCTION: 0x00589C70
void GraphicsStructures::MorphPartXMLBuilder::ReadAttributes(AttrList *attributeMap)
{
    morphName = (*static_cast<AttributeMap *>(attributeMap))[g_morphNameAttribute];
}

// FUNCTION: 0x00589C90
void GraphicsStructures::MorphNodeXMLBuilder::ReadAttributes(AttrList *attributeMap)
{
    typedef stdext::hash_map<ECBase::ECString, ECBase::ECString, ECBase::ECHashParams<ECBase::ECString> > AttrMap;
    morphName = (*static_cast<AttrMap *>(attributeMap))[g_morphNameAttribute];
}
