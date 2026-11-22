#include <vector>
#include <string>
#include <memory>
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(const ECDynArray& other); ~ECDynArray();
};
}
typedef ECBase::ECDynArray<std::wstring> Array;
// FUNCTION: 0x0053B1B0 std::_Uninit_fill_n
void* force_fill = (void*)(void(*)(Array*,unsigned int,const Array&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Array*,unsigned int,Array>;
void* force_alloc = (void*)(void(*)(Array*,unsigned int,const Array&,std::allocator<Array>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Array*,unsigned int,Array,std::allocator<Array> >;
