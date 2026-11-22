#include "ECBase/ECString.h"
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

template<class T> class ECDynArray {
public:
    int data[4];
    ECDynArray(const ECDynArray& other);
    ~ECDynArray();
};
}

// FUNCTION: 0x005E3F80 std::_Uninit_fill_n<ECBase::ECDynArray<ECBase::ECString>*> 
void* g_0_0 = (void*)(void(*)(ECBase::ECDynArray<ECBase::ECString>*,unsigned int,const ECBase::ECDynArray<ECBase::ECString>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<ECBase::ECDynArray<ECBase::ECString>*,unsigned int,ECBase::ECDynArray<ECBase::ECString> >;
void* g_0_1 = (void*)(void(*)(ECBase::ECDynArray<ECBase::ECString>*,unsigned int,const ECBase::ECDynArray<ECBase::ECString>&,std::allocator<ECBase::ECDynArray<ECBase::ECString> >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<ECBase::ECDynArray<ECBase::ECString>*,unsigned int,ECBase::ECDynArray<ECBase::ECString>,std::allocator<ECBase::ECDynArray<ECBase::ECString> > >;
void* g_0_2 = (void*)(void(*)(ECBase::ECDynArray<ECBase::ECString>*,unsigned int,const ECBase::ECDynArray<ECBase::ECString>&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<ECBase::ECDynArray<ECBase::ECString>*,unsigned int,ECBase::ECDynArray<ECBase::ECString> >;
void* g_0_3 = (void*)(void(*)(ECBase::ECDynArray<ECBase::ECString>*,unsigned int,const ECBase::ECDynArray<ECBase::ECString>&,std::allocator<ECBase::ECDynArray<ECBase::ECString> >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<ECBase::ECDynArray<ECBase::ECString>*,unsigned int,ECBase::ECDynArray<ECBase::ECString>,std::allocator<ECBase::ECDynArray<ECBase::ECString> > >;
