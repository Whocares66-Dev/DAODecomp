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

namespace SaveLoadProxy {
struct SaveEntry {
    int data[20];
    SaveEntry(const SaveEntry&);
    ~SaveEntry();
};
}
// FUNCTION: 0x006CD650 std::_Uninit_fill_n<SaveLoadProxy::SaveEntry*,unsigned int,SaveLoadProxy::SaveEntry,std::allocator<SaveLoadProxy::SaveEntry>>
void* g_0_0 = (void*)(void(*)(SaveLoadProxy::SaveEntry*,unsigned int,const SaveLoadProxy::SaveEntry&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<SaveLoadProxy::SaveEntry*,unsigned int,SaveLoadProxy::SaveEntry>;
void* g_0_1 = (void*)(void(*)(SaveLoadProxy::SaveEntry*,unsigned int,const SaveLoadProxy::SaveEntry&,std::allocator<SaveLoadProxy::SaveEntry>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<SaveLoadProxy::SaveEntry*,unsigned int,SaveLoadProxy::SaveEntry,std::allocator<SaveLoadProxy::SaveEntry> >;
void* g_0_2 = (void*)(void(*)(SaveLoadProxy::SaveEntry*,unsigned int,const SaveLoadProxy::SaveEntry&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<SaveLoadProxy::SaveEntry*,unsigned int,SaveLoadProxy::SaveEntry>;
void* g_0_3 = (void*)(void(*)(SaveLoadProxy::SaveEntry*,unsigned int,const SaveLoadProxy::SaveEntry&,std::allocator<SaveLoadProxy::SaveEntry>&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<SaveLoadProxy::SaveEntry*,unsigned int,SaveLoadProxy::SaveEntry,std::allocator<SaveLoadProxy::SaveEntry> >;
