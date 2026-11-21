#include <string>
#include <algorithm>
template<> std::basic_string<wchar_t>& std::basic_string<wchar_t>::operator=(const std::basic_string<wchar_t>&);
namespace GraphicsStructures {
struct ModelExport {
    std::wstring name;
    int unk1C, unk20, unk24;
};
}
// FUNCTION: 0x005658A0 std::_Copy_backward_opt
template GraphicsStructures::ModelExport* __cdecl std::_Copy_backward_opt(
    GraphicsStructures::ModelExport*, GraphicsStructures::ModelExport*, GraphicsStructures::ModelExport*,
    std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
