// The original translation unit of the object 0x005265E0..0x00527080 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ScaleformAtlasReader.h"
#include "StringMap.h"
#include "WideStringStream.h"
#include "XMLParser2/XMLAttributes.h"

namespace std
{
template <> wistream &wistream::operator>>(float &);

}

#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include <hash_map>

template <> __forceinline size_t stdext::hash_compare<ECBase::ECString>::operator()(const ECBase::ECString &key) const
{
    return ECBase::ECHashParams<ECBase::ECString>()(key);
}

// The atlas table is a stdext::hash_map<ECString, Range5>; its insert is out of line
// (0x00526830).
typedef stdext::hash_map<ECBase::ECString, Range5> AtlasRecordMap;

// FUNCTION: 0x00526830 stdext::_Hash::insert
template __declspec(noinline) std::pair<AtlasRecordMap::iterator, bool>
    AtlasRecordMap::_Mybase::insert(const AtlasRecordMap::value_type &);

// From src/GUI/0x005265E0_ScaleformAtlasReader_ScaleformAtlasReader.cpp
// FUNCTION: 0x005265E0
ScaleformAtlasReader::ScaleformAtlasReader(void *xmlName, void *atlasTable, void *textureNames)
    : XMLParser2::SimpleXMLBuilder(xmlName, true, (void *)0)
{
    this->atlasTable = (ScaleformAtlasMap *)atlasTable;
    this->textureNames = (ECBase::ECDynArray<ECBase::ECString> *)textureNames;
}

// From src/GUI/0x00526620_ScaleformAtlasReader_ScaleformAtlasReader.cpp
// FUNCTION: 0x00526620
ScaleformAtlasReader::~ScaleformAtlasReader()
{
}

// From src/GUI/0x00526DE0_ScaleformAtlasMap_Insert.cpp
// FUNCTION: 0x00526DE0
bool ScaleformAtlasMap::Insert(const ECBase::ECString &name, const Range5 &record)
{
    return reinterpret_cast<AtlasRecordMap *>(this)->insert(AtlasRecordMap::value_type(name, record)).second;
}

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
        Range5 rec;
        rec.a = 0.0f;
        rec.b = 0.0f;
        rec.idx = -1;
        rec.c = 0.0f;
        rec.d = 0.0f;
        rec.idx = (int)textureNames->InlineSize() - 1;
        std::wistream *is = &ss.stream;
        is->operator>>(rec.a);
        is->operator>>(rec.b);
        is->operator>>(rec.c);
        is->operator>>(rec.d);
        atlasTable->Insert(*attrMap->FindOrDefault(L"Name"), rec);
    }
}
