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

namespace ECBase {
class ECString {
public:
    int data[7];
};

template<class T> class ECDynArray {
public:
    int alloc;
    T* first;
    T* last;
    T* end;
    ECDynArray(const ECDynArray& other);
    ~ECDynArray();
};
}

// FUNCTION: 0x005E3EE0 std::_Uninit_copy<ECBase::ECDynArray<ECBase::ECString>*,ECBase::ECDynArray<ECBase::ECString>*>
void* g_0_1 = (void*)(ECBase::ECDynArray<ECBase::ECString>*(*)(ECBase::ECDynArray<ECBase::ECString>*, ECBase::ECDynArray<ECBase::ECString>*, ECBase::ECDynArray<ECBase::ECString>*, std::allocator<ECBase::ECDynArray<ECBase::ECString> >&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<ECBase::ECDynArray<ECBase::ECString>*, ECBase::ECDynArray<ECBase::ECString>*, std::allocator<ECBase::ECDynArray<ECBase::ECString> > >;
