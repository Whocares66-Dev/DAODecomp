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
// Keep the header's four-word vector layout separate from the STL vector.
#define vector ObjectNodeLightReferenceVector
#include "Renderer/ObjectNodeLightReference.h"
#undef vector


namespace General { template<class T0> struct SafePointer; }
namespace General { template<> struct SafePointer<Renderer::ObjectNodeLightReference> { int d[2];  SafePointer<Renderer::ObjectNodeLightReference>& operator=(const SafePointer<Renderer::ObjectNodeLightReference>&); bool operator==(const SafePointer<Renderer::ObjectNodeLightReference>& o) const { return d[0] == o.d[0]; } bool operator<(const SafePointer<Renderer::ObjectNodeLightReference>& o) const { return d[0] < o.d[0]; } }; SafePointer<Renderer::ObjectNodeLightReference>& SafePointer<Renderer::ObjectNodeLightReference>::operator=(const SafePointer<Renderer::ObjectNodeLightReference>& o) { d[0] = o.d[0]; d[1] = o.d[1]; return *this; } }
// FUNCTION: 0x004FD7B0 std::_Copy_opt<General::SafePointer<Renderer::ObjectNodeLightReference>*>
void* g_0_0 = (void*)(General::SafePointer<Renderer::ObjectNodeLightReference>*(*)(General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>* >;
void* g_0_1 = (void*)(General::SafePointer<Renderer::ObjectNodeLightReference>*(*)(General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(General::SafePointer<Renderer::ObjectNodeLightReference>*(*)(General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(General::SafePointer<Renderer::ObjectNodeLightReference>*(*)(General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(General::SafePointer<Renderer::ObjectNodeLightReference>*(*)(General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>*,std::forward_iterator_tag >;
