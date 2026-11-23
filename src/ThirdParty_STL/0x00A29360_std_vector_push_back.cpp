#include <vector>
#include <string>
namespace std {
template<> basic_string<wchar_t>::basic_string(const wstring&);
template<> basic_string<wchar_t>::~basic_string();
template<> wstring& basic_string<wchar_t>::operator=(const wstring&);
}
#include "EC/ModelPlacement.h"

// FUNCTION: 0x00A29360 std::vector<EC::ModelPlacement::LightmapAtlas>::push_back
template void std::vector<EC::ModelPlacement::LightmapAtlas>::push_back(const EC::ModelPlacement::LightmapAtlas&);
