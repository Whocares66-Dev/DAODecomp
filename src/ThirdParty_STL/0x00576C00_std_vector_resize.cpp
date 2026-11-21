#include <vector>
#include <string>
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();
struct MeshLightmapRecord { std::wstring unk0; int unk1C[4]; std::wstring unk2C; };
// FUNCTION: 0x00576C00 std::vector<MeshLightmapRecord>::resize
template class std::vector<MeshLightmapRecord>;
