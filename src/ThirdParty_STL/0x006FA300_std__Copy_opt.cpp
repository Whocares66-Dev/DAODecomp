#include <algorithm>
#pragma pack(push, 1)
struct Buffer { char pad0, pad1, pad2; int data[16]; char tail; };
#pragma pack(pop)
class CResRef {
public:
    int data[17];
    void* CopyLowered(void*, void*);
    CResRef& operator=(const CResRef& other) {
        Buffer buffer;
        CopyLowered(&buffer.data, (void*)&other);
        return *this;
    }
};
namespace CSAreaList {
struct Entry { int unk0; CResRef resRef; };
}
// FUNCTION: 0x006FA300 std::_Copy_opt<CSAreaList::Entry*,CSAreaList::Entry*>
template CSAreaList::Entry* std::_Copy_opt(CSAreaList::Entry*, CSAreaList::Entry*, CSAreaList::Entry*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
