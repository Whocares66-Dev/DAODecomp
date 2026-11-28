#include "GraphicsStructures/MorphBuilderXML.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/MorphPartXMLBuilder.h"
#include "GraphicsStructures/MorphNodeXMLBuilder.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECStringHashParams.h"
#include "Resources.h"

extern "C" int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

template <> bool ECBase::ECDynArray<ECBase::ECString>::Contains(const ECBase::ECString &);
template <> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString &);

typedef stdext::hash_map<ECBase::ECString, GraphicsStructures::Morph::NodeInfo> MorphNodeMap;
template <> MorphNodeMap::size_type MorphNodeMap::_Mybase::count(const ECBase::ECString &) const;
template <> GraphicsStructures::Morph::NodeInfo &MorphNodeMap::operator[](const ECBase::ECString &);

struct MorphSource
{
    void *data;
    int size;
};

extern ECBase::ECString g_morphNameAttribute;
extern ECBase::ECString g_morphBuilderMorExtension;

// From
// src/Rendering/0x00587BD0_GraphicsStructures_MorphBuilderXML_MorphBuilderXML.cpp
// FUNCTION: 0x00587BD0
GraphicsStructures::MorphBuilderXML::MorphBuilderXML(void *owner) : unk10(0), owner(owner), unk18(0)
{
}

// From
// src/Rendering/0x00587C00_GraphicsStructures_MorphBuilderXML_MorphBuilderXML.cpp
// FUNCTION: 0x00587C00
GraphicsStructures::MorphBuilderXML::~MorphBuilderXML()
{
    unk10 = 0;
    unk18 = 0;
}

// From
// src/Rendering/0x00587C20_GraphicsStructures_MorphBuilderXML_TakeMorph.cpp
// FUNCTION: 0x00587C20
void *GraphicsStructures::MorphBuilderXML::TakeMorph()
{
    void *p = unk10;
    unk10 = 0;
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
            delete reinterpret_cast<Morph *>(unk10);
            unk10 = 0;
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
            if (c->morphName.empty() || !reinterpret_cast<Morph *>(unk10)->partNames.Contains(c->morphName))
            {
                reinterpret_cast<Morph *>(unk10)->partNames.push_back(c->morphName);
            }
            return true;
        }
        if (_wcsicmp(name, L"TintFile") == 0)
        {
            *done = true;
            MorphPartXMLBuilder *c = static_cast<MorphPartXMLBuilder *>(child);
            reinterpret_cast<Morph *>(unk10)->tintFileNames.push_back(c->morphName);
            return true;
        }
        if (_wcsicmp(name, L"MeshHierarchy") == 0)
        {
            *done = true;
            MorphNodeXMLBuilder *c = static_cast<MorphNodeXMLBuilder *>(child);
            if (c->flag64)
            {
                if (!(unsigned char)reinterpret_cast<MorphNodeMap *>(&reinterpret_cast<Morph *>(unk10)->nodes.map)
                         ->count(c->morphName))
                {
                    MorphNodeMap *m = reinterpret_cast<MorphNodeMap *>(&reinterpret_cast<Morph *>(unk10)->nodes.map);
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
    MorphSource src;
    src.data = const_cast<Resources *>(r)->Data();
    src.size = size;
    return FUN_005895D0(&src);
}

// From
// src/Rendering/0x00589B70_GraphicsStructures_MorphBuilderXML_ReadAttributes.cpp
// FUNCTION: 0x00589B70
void GraphicsStructures::MorphBuilderXML::ReadAttributes(void *attributeMap)
{
    unk10 = reinterpret_cast<char *>(new GraphicsStructures::Morph(owner));
    if (unk10 == 0)
    {
        unk18 = 3;
        return;
    }
    MorphPartXMLBuilder::AttributeMap *attrs = static_cast<MorphPartXMLBuilder::AttributeMap *>(attributeMap);
    reinterpret_cast<Morph *>(unk10)->name = (*attrs)[g_morphNameAttribute];
    unsigned int pos = reinterpret_cast<Morph *>(unk10)->name.find(g_morphBuilderMorExtension, 0);
    if (pos != 0xffffffff)
    {
        reinterpret_cast<Morph *>(unk10)->name = reinterpret_cast<Morph *>(unk10)->name.Left(pos);
    }
}
