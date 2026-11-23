#include <vector>
#include <string>
namespace std {
template<> basic_string<wchar_t>::basic_string(const wstring&);
template<> basic_string<wchar_t>::~basic_string();
template<> wstring& basic_string<wchar_t>::operator=(const wstring&);
}
#include "EC/ModelPlacement.h"

typedef std::vector<EC::ModelPlacement::LightmapAtlas> AtlasVector;

// FUNCTION: 0x00A292B0 std::vector<EC::ModelPlacement::LightmapAtlas>::insert
template AtlasVector::iterator AtlasVector::insert(iterator, const value_type&);
