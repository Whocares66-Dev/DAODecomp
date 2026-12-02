// The original translation unit of the object 0x00588960..0x005890F0 (tools/tu_map.py), functions in exe order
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
template <> std::wistream &std::wistream::get(wchar_t &ch);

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

// Kept first. FUN_00588A60 (0x00588A60) passes VertexElement's constructor to the array-new helper, and
// VC8 orders two of its loads by that constructor's declaration number: it has to be 24..63 modulo 64.
// With nothing before this line it is always 32, whatever the other headers declare.
#include "GraphicsStructures/VertexElement.h"
#include "GraphicsStructures/MorphNodeXMLBuilder.h"
#include "GraphicsStructures/Morph.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Graphics/MaterialObject.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "dao_vc8_intrin.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"

template <> ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder *>::ECDynArray(unsigned int);

template <> inline ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder *>::~ECDynArray()
{
}

template <> void std::vector<GraphicsStructures::StreamDataXMLBuilder *>::_Tidy() throw();

template <> void std::vector<unsigned int>::push_back(const unsigned int &);

extern "C" int __cdecl _wcsicmp(const wchar_t *, const wchar_t *);

extern GraphicsStructures::StreamDataXMLBuilder *DAT_00c32358;

extern ECBase::ECString g_morphNameAttribute;

static __forceinline GraphicsStructures::StreamDataXMLBuilder **LookupStream(
    ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder *> &arr, unsigned int i)
{
    if (i < arr.InlineSize())
        return &arr.CheckedAt(i);
    return &DAT_00c32358;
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

template <> ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray(unsigned int);

template <> void std::vector<Math::VectorUA4f>::push_back(const Math::VectorUA4f &);

template <> __declspec(nothrow) void std::vector<Math::VectorUA4f>::_Tidy();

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

// FUNCTION: 0x00588A60
bool GraphicsStructures::MorphNodeXMLBuilder::FUN_00588A60(Gff4::StructReader *reader)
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
                        nodeInfo.material->SetVector4Parameter(&key, reinterpret_cast<const Math::Float4 &>(values[0]));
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
