#include <vector>
#include <iterator>

namespace ECBase {
struct PrereqItem { int pad[4]; };
template<class T> class ECDynArray : public std::vector<T> {
public:
    void* operator=(void* other);
};
}

struct Elem14 {
    unsigned short unk0;
    ECBase::ECDynArray<ECBase::PrereqItem> unk4;
};

// FUNCTION: 0x004E7E40 std::_Copy_backward_opt<Elem14*>
template Elem14* __cdecl std::_Copy_backward_opt(Elem14*, Elem14*, Elem14*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
