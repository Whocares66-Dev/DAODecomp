#include "ScaleformAtlasReader.h"
#include "ECBase/ECString.h"
#include <map>

// The atlas table is a std::map<ECString, Range5>; its insert is out of line
// (0x00526830).
typedef std::map<ECBase::ECString, Range5> AtlasRecordMap;
template <>
std::pair<AtlasRecordMap::iterator, bool> AtlasRecordMap::_Mybase::insert(const AtlasRecordMap::value_type &);

// From src/GUI/0x00526DE0_ScaleformAtlasMap_Insert.cpp
// FUNCTION: 0x00526DE0
bool ScaleformAtlasMap::Insert(const ECBase::ECString &name, const Range5 &record)
{
    return reinterpret_cast<AtlasRecordMap *>(this)->insert(AtlasRecordMap::value_type(name, record)).second;
}
