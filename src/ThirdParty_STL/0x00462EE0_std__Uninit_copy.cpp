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
// Keep the header's layout-only vector separate from the VC8 STL template.
#define vector ObjectNodeLightReference_vector
#include "Renderer/ObjectNodeLightReference.h"  // verified class header (tools/adopt.py)
#undef vector

namespace General {
template<class T> class SafePointer {
public:
    int unk0;
    unsigned char unk4;
    SafePointer(const SafePointer& source);
    ~SafePointer();
};
}

// FUNCTION: 0x00462EE0 std::_Uninit_copy<General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>*>
void* g_0_0 = (void*)(General::SafePointer<Renderer::ObjectNodeLightReference>*(*)(General::SafePointer<Renderer::ObjectNodeLightReference>*, General::SafePointer<Renderer::ObjectNodeLightReference>*, General::SafePointer<Renderer::ObjectNodeLightReference>*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<General::SafePointer<Renderer::ObjectNodeLightReference>*, General::SafePointer<Renderer::ObjectNodeLightReference>*>;
void* g_0_1 = (void*)(General::SafePointer<Renderer::ObjectNodeLightReference>*(*)(General::SafePointer<Renderer::ObjectNodeLightReference>*, General::SafePointer<Renderer::ObjectNodeLightReference>*, General::SafePointer<Renderer::ObjectNodeLightReference>*, std::allocator<General::SafePointer<Renderer::ObjectNodeLightReference>>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<General::SafePointer<Renderer::ObjectNodeLightReference>*, General::SafePointer<Renderer::ObjectNodeLightReference>*, std::allocator<General::SafePointer<Renderer::ObjectNodeLightReference>>>;
void* g_0_2 = (void*)(General::SafePointer<Renderer::ObjectNodeLightReference>*(*)(General::SafePointer<Renderer::ObjectNodeLightReference>*, General::SafePointer<Renderer::ObjectNodeLightReference>*, General::SafePointer<Renderer::ObjectNodeLightReference>*, std::_Scalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<General::SafePointer<Renderer::ObjectNodeLightReference>*, General::SafePointer<Renderer::ObjectNodeLightReference>*>;
void* g_0_3 = (void*)(General::SafePointer<Renderer::ObjectNodeLightReference>*(*)(General::SafePointer<Renderer::ObjectNodeLightReference>*, General::SafePointer<Renderer::ObjectNodeLightReference>*, General::SafePointer<Renderer::ObjectNodeLightReference>*, std::allocator<General::SafePointer<Renderer::ObjectNodeLightReference>>&, std::_Scalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<General::SafePointer<Renderer::ObjectNodeLightReference>*, General::SafePointer<Renderer::ObjectNodeLightReference>*, std::allocator<General::SafePointer<Renderer::ObjectNodeLightReference>>>;
