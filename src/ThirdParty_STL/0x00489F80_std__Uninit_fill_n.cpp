#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

namespace Renderer { class ObjectNodeLightReference; }
namespace General {
template<class T> class SafePointer {
public:
    int data[37];
    SafePointer(const SafePointer& other);
    ~SafePointer();
};
}
typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightRefPtr;
// FUNCTION: 0x00489F80 std::_Uninit_fill_n<General::SafePointer<Renderer::ObjectNodeLightReference>*,unsigned int,General::SafePointer<Renderer::ObjectNodeLightReference>>
void* g_0_0 = (void*)(void(*)(LightRefPtr*,unsigned int,const LightRefPtr&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<LightRefPtr*,unsigned int,LightRefPtr>;
