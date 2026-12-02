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
extern std::wstring g_morphNameAttribute;

static __forceinline GraphicsStructures::StreamDataXMLBuilder **LookupStream(
    ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder *> &arr, unsigned int i)
{
    if (i < arr.InlineSize())
        return &arr.CheckedAt(i);
    return &DAT_00c32358;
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
    morphName = (*static_cast<stdext::hash_map<std::wstring, ECBase::ECString> *>(attributeMap))[g_morphNameAttribute];
}
