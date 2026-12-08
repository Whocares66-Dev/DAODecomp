// The original translation unit of the object 0x005265E0..0x00527080 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "ScaleformAtlasReader.h"
#include "GUI/ScaleformAtlas.h"
#include "StringMap.h"
#include "WideStringStream.h"
#include "XMLParser2/XMLAttributes.h"
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include <hash_map>
namespace ECBase { template <class T> class ECDynArray; }

// The atlas table is a stdext::hash_map<ECString, AtlasEntry>; its insert is out of line
// (0x00526830).
typedef StringMap<GUI::AtlasEntry, ECBase::ECString> AtlasRecordMap;

// From src/GUI/0x005265E0_ScaleformAtlasReader_ScaleformAtlasReader.cpp
// FUNCTION: 0x005265E0
ScaleformAtlasReader::ScaleformAtlasReader(ECBase::ECString *xmlName, GUI::ScaleformAtlas *atlas, ECBase::ECDynArray<ECBase::ECString> *textureNames)
    : XMLParser2::SimpleXMLBuilder(xmlName, true, 0)
{
    this->atlas = atlas;
    this->textureNames = textureNames;
}

// From src/GUI/0x00526620_ScaleformAtlasReader_ScaleformAtlasReader.cpp
// FUNCTION: 0x00526620
ScaleformAtlasReader::~ScaleformAtlasReader()
{
}

// FUNCTION: 0x00526830 stdext::_Hash::insert
template std::pair<AtlasRecordMap::Map::iterator, bool> AtlasRecordMap::Map::_Mybase::insert(
    const AtlasRecordMap::Map::value_type &);

// From src/GUI/0x00526DE0_ScaleformAtlasMap_Insert.cpp
// FUNCTION: 0x00526DE0 StringMap<GUI::AtlasEntry,ECBase::ECString>::Insert

// From src/GUI/0x00526E80_ScaleformAtlasReader_StartElement.cpp
// FUNCTION: 0x00526E80
void ScaleformAtlasReader::StartElement(const ECBase::ECString &elementName, XMLParser2::XMLAttributes &attributes)
{
    StringMap<ECBase::ECString, ECBase::ECString> *attrMap =
        reinterpret_cast<StringMap<ECBase::ECString, ECBase::ECString> *>(&attributes);
    if (const_cast<ECBase::ECString &>(elementName) == L"AtlasTexture")
    {
        textureNames->push_back(*attrMap->FindOrDefault(L"Name"));
    }
    else if (const_cast<ECBase::ECString &>(elementName) == L"SourceTexture")
    {
        WideStringStream ss;
        ss.ResetWideStringStream(*attrMap->FindOrDefault(L"OffsetAndScale"));
        GUI::AtlasEntry rec;
        rec.u0 = 0.0f;
        rec.v0 = 0.0f;
        rec.index = -1;
        rec.u1 = 0.0f;
        rec.v1 = 0.0f;
        rec.index = (int)textureNames->InlineSize() - 1;
        std::wistream *is = &ss.stream;
        is->operator>>(rec.u0);
        is->operator>>(rec.v0);
        is->operator>>(rec.u1);
        is->operator>>(rec.v1);
        atlas->entries.Insert(*attrMap->FindOrDefault(L"Name"), rec);
    }
}
