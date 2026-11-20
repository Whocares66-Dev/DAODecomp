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

struct AddInItem {
    int data[0x1D0 / 4];
    AddInItem(const AddInItem&);
    ~AddInItem();
};
// FUNCTION: 0x004A0860 std::_Uninit_fill_n<AddInItem*,unsigned int,AddInItem>
void* force_nonscalar = (void*)(void(*)(AddInItem*, unsigned int, const AddInItem&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<AddInItem*, unsigned int, AddInItem>;
