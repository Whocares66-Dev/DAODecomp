#include <memory>
#include <string>
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0, unk4, unk8, unkC;
    ECDynArray(const ECDynArray& other);
    ~ECDynArray();
};
}
typedef ECBase::ECDynArray<std::wstring> Array;
// FUNCTION: 0x0053B0C0 std::_Uninit_copy
void* force_copy = (void*)(Array*(*)(Array*,Array*,Array*,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<Array*,Array*>;
void* force_alloc_copy = (void*)(Array*(*)(Array*,Array*,Array*,std::allocator<Array>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<Array*,Array*,std::allocator<Array> >;
