#include <vector>

namespace DADM {
class MessageEntry {
public:
    ~MessageEntry();
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool release);
};
}

// FUNCTION: 0x004A6790
void ECBase::ECDynArray<DADM::MessageEntry*>::Clear(bool release)
{
    unsigned int count = (unsigned int)size();
    for (unsigned int i = 0; i < count; ++i) {
        DADM::MessageEntry* p = (*this)[i];
        if (p != 0) {
            p->~MessageEntry();
            operator delete(p);
        }
    }
    if (release) {
        erase(begin(), end());
        std::vector<DADM::MessageEntry*>().swap(*this);
    } else {
        resize(0, 0);
    }
}
