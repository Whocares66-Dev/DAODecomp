#include <vector>
#include <algorithm>
namespace Graphics { class MaterialStateEntry { int d[3]; }; }
// FUNCTION: 0x004FAA30 std::_Move_backward<Graphics::MaterialStateEntry*>
void* g_0 = (void*)(Graphics::MaterialStateEntry*(*)(Graphics::MaterialStateEntry*,Graphics::MaterialStateEntry*,Graphics::MaterialStateEntry*))&std::_Move_backward<Graphics::MaterialStateEntry*,Graphics::MaterialStateEntry*>;
