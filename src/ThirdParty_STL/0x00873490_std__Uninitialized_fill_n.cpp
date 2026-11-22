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
#define std AddInItemStd
#include "AddInItem.h"
#undef std
// FUNCTION: 0x00873490 std::vector<AddInItem>::_Ufill
template<> AddInItem* std::vector<AddInItem>::_Ufill(AddInItem* ptr, size_type count, const AddInItem& value)
{
    stdext::unchecked_uninitialized_fill_n(ptr, count, value, this->_Alval);
    return reinterpret_cast<AddInItem*>(reinterpret_cast<char*>(ptr) + count * 0x4c);
}


template class std::vector<AddInItem>;
