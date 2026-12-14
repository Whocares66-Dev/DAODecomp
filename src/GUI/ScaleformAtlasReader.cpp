// The original translation unit of the object 0x005265E0..0x00527080 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "ScaleformAtlasReader.h"
#include "GUI/ScaleformAtlas.h"
#include "ECBase/ECDynArray.h"
#include "WideStringStream.h"

// From src/GUI/0x005265E0_ScaleformAtlasReader_ScaleformAtlasReader.cpp
// FUNCTION: 0x005265E0
ScaleformAtlasReader::ScaleformAtlasReader(const ECBase::ECString &xmlName, GUI::ScaleformAtlas *atlas,
                                           ECBase::ECDynArray<ECBase::ECString> *textureNames)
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

bool ScaleformAtlasReader::ParseAtlas()
{
    return Parse();
}

// FUNCTION: 0x00526640 [thunk]:ScaleformAtlasReader::`vector deleting destructor'
// FUNCTION: 0x00526650 ScaleformAtlasReader::`scalar deleting destructor'

// FUNCTION: 0x00526670 std::_Construct<std::pair<ECBase::ECString const,GUI::AtlasEntry>,std::pair<ECBase::ECString const,GUI::AtlasEntry> >
// FUNCTION: 0x005266F0 std::list<std::pair<ECBase::ECString const,GUI::AtlasEntry> >::_Buynode
// FUNCTION: 0x00526790 std::list<std::pair<ECBase::ECString const,GUI::AtlasEntry> >::_Incsize
// FUNCTION: 0x00526830 stdext::_Hash<ECBase::ECString,GUI::AtlasEntry>::insert

// From src/GUI/0x00526DE0_ScaleformAtlasMap_Insert.cpp
// FUNCTION: 0x00526DE0 ECBase::ECHashMap<ECBase::ECString, GUI::AtlasEntry>::Insert

// From src/GUI/0x00526E80_ScaleformAtlasReader_StartElement.cpp
// FUNCTION: 0x00526E80
void ScaleformAtlasReader::StartElement(const ECBase::ECString &elementName, Online::NameValueMap &attributes)
{
    if (elementName == L"AtlasTexture")
    {
        textureNames->push_back(*attributes.Find(L"Name"));
    }
    else if (elementName == L"SourceTexture")
    {
        WideStringStream ss;
        ss.ResetWideStringStream(*attributes.Find(L"OffsetAndScale"));
        GUI::AtlasEntry rec;
        rec.u0 = 0.0f;
        rec.v0 = 0.0f;
        rec.index = -1;
        rec.u1 = 0.0f;
        rec.v1 = 0.0f;
        rec.index = int(textureNames->InlineSize()) - 1;
        std::wistream &is = ss.stream;
        is >> rec.u0;
        is >> rec.v0;
        is >> rec.u1;
        is >> rec.v1;
        atlas->entries.Insert(*attributes.Find(L"Name"), rec);
    }
}
