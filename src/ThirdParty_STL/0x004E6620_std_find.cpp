// VC8 unchecked list iterator keeps both container and node pointers.
// The original is the _Find loop, with ECString elements (comparison at 0x004C0DE0).
#define _HAS_ITERATOR_DEBUGGING 0
#include <list>
#include <algorithm>

namespace ECBase {
class ECString {
public:
    int unk0;
    void* data4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned capacity18;
    bool operator==(const ECString& other);  // 0x004C0DE0
};
}

// FUNCTION: 0x004E6620 std::_Find
template std::list<ECBase::ECString>::_Iterator<false> std::_Find(std::list<ECBase::ECString>::_Iterator<false>, std::list<ECBase::ECString>::_Iterator<false>, const ECBase::ECString&);


