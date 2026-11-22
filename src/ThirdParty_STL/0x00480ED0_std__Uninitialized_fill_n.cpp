#include "AddInItem.h"  // verified class header (tools/adopt.py)
namespace std {
template<class T> class allocator {};
struct _Nonscalar_ptr_iterator_tag {};
struct _Range_checked_iterator_tag {};
template<class It, class Count, class Value, class Alloc>
void _Uninit_fill_n(It, Count, const Value&, Alloc&, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
template<class A, class B> __forceinline _Nonscalar_ptr_iterator_tag _Ptr_cat(const A&, const B&) { return _Nonscalar_ptr_iterator_tag(); }
template<> struct vector<AddInItem> {
    allocator<AddInItem> _Alval;
    AddInItem* _Myfirst;
    AddInItem* _Mylast;
    AddInItem* _Myend;
    AddInItem* _Ufill(AddInItem* first, unsigned count, const AddInItem& value);
};
}
// FUNCTION: 0x00480ED0 std::vector<AddInItem>::_Ufill
AddInItem* std::vector<AddInItem>::_Ufill(AddInItem* first, unsigned count, const AddInItem& value) {
    std::_Nonscalar_ptr_iterator_tag category;
    std::_Uninit_fill_n(first, count, value, _Alval, category, std::_Range_checked_iterator_tag());
    // This instantiation advances by the 0x124-byte stride used in the executable.
    return reinterpret_cast<AddInItem*>(reinterpret_cast<char*>(first) + count * 0x124u);
}
