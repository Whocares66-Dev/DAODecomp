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

template <> bool ECBase::ECDynArray<ECBase::ECString>::Contains(const ECBase::ECString &);
template <> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString &);

typedef stdext::hash_map<ECBase::ECString, GraphicsStructures::Morph::NodeInfo> MorphNodeMap;
template <> MorphNodeMap::size_type MorphNodeMap::_Mybase::count(const ECBase::ECString &) const;
template <> GraphicsStructures::Morph::NodeInfo &MorphNodeMap::operator[](const ECBase::ECString &);

ECBase::ECString g_morphNameAttribute(L"Name");
ECBase::ECString g_morphBuilderMorExtension(L".mor");

// From
// src/Rendering/0x00587BD0_GraphicsStructures_MorphBuilderXML_MorphBuilderXML.cpp
// FUNCTION: 0x00587BD0
GraphicsStructures::MorphBuilderXML::MorphBuilderXML(void *owner) : morph(0), owner(owner), unk18(0)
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
    return FUN_005895D0(&src);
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

// FUNCTION: 0x005895D0
bool MorphBuilderXML::FUN_005895D0(const void *source)
{
    Gff4::ImageView *image = const_cast<Gff4::ImageView *>(static_cast<const Gff4::ImageView *>(source));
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
            if (builder.FUN_00588A60(&reader))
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
