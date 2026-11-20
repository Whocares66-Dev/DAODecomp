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

struct AddInXmlEntry { int data[177]; AddInXmlEntry(const AddInXmlEntry& other); ~AddInXmlEntry(); };
// FUNCTION: 0x005F7390 std::_Uninit_fill_n<AddInXmlEntry*>
void* g_0_0 = (void*)(void(*)(AddInXmlEntry*,unsigned int,const AddInXmlEntry&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<AddInXmlEntry*,unsigned int,AddInXmlEntry>;
void* g_0_1 = (void*)(void(*)(AddInXmlEntry*,unsigned int,const AddInXmlEntry&,std::allocator<AddInXmlEntry>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<AddInXmlEntry*,unsigned int,AddInXmlEntry,std::allocator<AddInXmlEntry> >;
