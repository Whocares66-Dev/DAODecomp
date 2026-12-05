// The original translation unit of the object 0x005895D0..0x00589C70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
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
#include "GraphicsStructures/TransformBuilder.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#include <ctype.h>
#include "WideStringStream.h"
#include <stddef.h>

extern "C" int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

typedef stdext::hash_map<ECBase::ECString, GraphicsStructures::Morph::NodeInfo> MorphNodeMap;

template <> GraphicsStructures::Morph::NodeInfo &MorphNodeMap::operator[](const ECBase::ECString &);

template <> MorphNodeMap::iterator MorphNodeMap::_Mybase::lower_bound(const ECBase::ECString &);

// The exe's 0x005066E0 (the string maps' key test, one body for every value type): `!empty() && find != end`.
template <> __declspec(noinline) MorphNodeMap::size_type MorphNodeMap::_Mybase::count(const ECBase::ECString &key) const
{
    return !empty() && const_cast<_Hash *>(this)->find(key) != end();
}

ECBase::ECString g_morphNameAttribute(L"Name");

ECBase::ECString g_morphBuilderMorExtension(L".mor");

// out of line in the exe (0x004D29A0)
template __declspec(noinline) std::wistream &std::wistream::get(wchar_t &ch);

__forceinline void StoreVector(float *out, const float &x, const float &y, const float &z)
{
    __declspec(align(16)) Math::Vector4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    *(__m128 *)out = *(__m128 *)&v;
}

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
    memcpy(&offset, reader.dataPtr + field.offset, sizeof(offset));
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
        const wchar_t *name = static_cast<const wchar_t *>(root.ReadStringPtr(field, &names.data));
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
            const wchar_t *partName = static_cast<const wchar_t *>(Gff4::ReadStringPtrAt(base, elementOffset));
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
            const wchar_t *tintName = static_cast<const wchar_t *>(Gff4::ReadStringPtrAt(base, elementOffset));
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
bool GraphicsStructures::MorphBuilderXML::EndChildElement(const wchar_t *name, void *child, bool *done)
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
bool GraphicsStructures::MorphBuilderXML::Load(const void *resourceHandle)
{
    const Resources *r = static_cast<const Resources *>(resourceHandle);
    if (r->resource == 0)
    {
        return false;
    }
    int size = const_cast<Resources *>(r)->Size();
    Gff4::ImageView src;
    src.data = const_cast<Resources *>(r)->Data();
    src.size = size;
    return Load(&src);
}

// From
// src/Rendering/0x00589B70_GraphicsStructures_MorphBuilderXML_ReadAttributes.cpp
// FUNCTION: 0x00589B70
void GraphicsStructures::MorphBuilderXML::ReadAttributes(void *attributeMap)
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
