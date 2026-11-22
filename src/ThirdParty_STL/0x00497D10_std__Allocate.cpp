#include <new>
#include "AddInItem.h"  // verified class header (tools/adopt.py)

// VC8 xmemory's allocation template, isolated from its conflicting STL types.
namespace std {
template<class T> inline T* _Allocate(size_t count, T*)
{
    if (count <= 0)
        count = 0;
    else if ((size_t(-1) / count) < sizeof(T))
        _THROW_NCEE(std::bad_alloc, NULL);
    return (T*)::operator new(count * sizeof(T));
}
}
// FUNCTION: 0x00497D10 std::_Allocate<AddInItem*>
void* g_0_0 = (void*)(AddInItem*(*)(unsigned int,AddInItem*))&std::_Allocate<AddInItem >;
