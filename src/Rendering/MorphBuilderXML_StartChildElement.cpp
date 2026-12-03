// The original translation unit of the object 0x005890F0..0x005895D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/MorphBuilderXML.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/MorphPartXMLBuilder.h"
#include "GraphicsStructures/MorphNodeXMLBuilder.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECStringHashParams.h"
#include "Resources.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
// The legacy reader's symbol names Morph, but it receives a MorphNodeXMLBuilder
// in ECX. Keep the two spellings linked until that translation unit is moved.
#pragma comment(linker,                                                                                                \
                "/alternatename:?FUN_00588A60@MorphNodeXMLBuilder@GraphicsStructures@@QAE_NPAVStructReader@Gff4@@@Z="  \
                "?ReadNode@Morph@GraphicsStructures@@QAE_NPAUStructReader@Gff4@@@Z")

extern "C" int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

typedef stdext::hash_map<ECBase::ECString, GraphicsStructures::Morph::NodeInfo> MorphNodeMap;

template <> GraphicsStructures::Morph::NodeInfo &MorphNodeMap::operator[](const ECBase::ECString &);

ECBase::ECString g_morphNameAttribute(L"Name");

ECBase::ECString g_morphBuilderMorExtension(L".mor");

// Kept first. FUN_00588A60 (0x00588A60) passes VertexElement's constructor to the array-new helper, and
// VC8 orders two of its loads by that constructor's declaration number: it has to be 24..63 modulo 64.
// With nothing before this line it is always 32, whatever the other headers declare.
#include "GraphicsStructures/VertexElement.h"
#include "Graphics/MaterialObject.h"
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
    return &DAT_00c32358;
}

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

// From
// src/Rendering/0x005890F0_GraphicsStructures_MorphBuilderXML_StartChildElement.cpp
// FUNCTION: 0x005890F0
void *GraphicsStructures::MorphBuilderXML::StartChildElement(const wchar_t *name, void *attributeMap)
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

namespace GraphicsStructures
{
static __forceinline unsigned StringListCount(const Gff4::StructReader::ListPointer &list, const char *base)
{
    if (!base || list.offset == ~0u)
        return 0;
    unsigned result;
    memcpy(&result, base + list.offset, sizeof(result));
    return result;
}

static __forceinline unsigned NodeListCount(const Gff4::ListReader &list)
{
    return list.first ? *list.first : 0u;
}

static __forceinline int MorphListOffset(const Gff4::StructReader &reader, const Gff4::Field &field)
{
    int offset;
    memcpy(&offset, reader.dataPtr + field.unk08, sizeof(offset));
    return offset;
}

static __forceinline void InitMorphNodeList(Gff4::ListReader &list, const Gff4::StructReader &reader,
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
        list.base = reinterpret_cast<char *>(reader.image) + offset + reader.image->dataBase;
        list.imageAddress = reinterpret_cast<unsigned int>(reader.image);
        list.imageSize = reader.imageSize;
        list.elementType = type;
    }
}

// These two inlined calls preserve VC8's string-temporary layout and push_back
// argument order in both name-list loops.
static __forceinline void AppendMorphEntry(ECBase::ECDynArray<ECBase::ECString> &names, const ECBase::ECString &name)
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

static __forceinline Morph::NodeInfo &GetMorphNode(MorphNodeMap &nodes, const ECBase::ECString &name)
{
    return nodes[name];
}

} // namespace GraphicsStructures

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
// src/Rendering/0x00589440_GraphicsStructures_TransformBuilder_ParseFloatList.cpp
// FUNCTION: 0x00589440
void GraphicsStructures::TransformBuilder::ParseFloatList()
{
    WideStringStream ss;
    wchar_t ch;
    float v;
    const wchar_t *savedText = (const wchar_t *)XMLNodeBuilder_data.unk8;
    ss.stream.clear();
    ss.stream << savedText;
    for (;;)
    {
        int d = iswdigit(ss.FUN_004D29C0());
        while (!d && (wchar_t)ss.FUN_004D29C0() != L'.' && (wchar_t)ss.FUN_004D29C0() != L'-' && !ss.AtEnd())
        {
            ss.stream.get(ch);
            d = iswdigit(ss.FUN_004D29C0());
        }
        if (ss.AtEnd() == 1)
            break;
        ss.stream >> v;
        TransformBuilder_data.push_back(v);
    }
}
