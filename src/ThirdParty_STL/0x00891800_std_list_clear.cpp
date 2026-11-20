#include <list>
#include <utility>

namespace Input {
struct BindingList {
    int unk0;
    void* head;
    int size;
    ~BindingList();
    bool operator==(const BindingList&) const { return true; }
    bool operator<(const BindingList&) const { return false; }
};
}

// FUNCTION: 0x00891800 std::list<std::pair<int const ,Input::BindingList>,std::allocator<std::pair<int const ,Input::BindingList> > >::clear
template class std::list<std::pair<const int, Input::BindingList> >;
