#include <algorithm>
namespace Renderer {
class SQObject;
struct SOMaterialSort { struct Less { bool operator()(SQObject* const&, SQObject* const&) const; }; };
}
// FUNCTION: 0x00471F20 std::_Sort<Renderer::SQObject**,int,Renderer::SOMaterialSort::Less>
template void std::_Sort(Renderer::SQObject**, Renderer::SQObject**, int, Renderer::SOMaterialSort::Less);
