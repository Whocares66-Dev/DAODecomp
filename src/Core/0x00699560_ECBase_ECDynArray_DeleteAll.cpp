#include <vector>

struct unk_ptr;

namespace ECBase {
template<class T> class ECDynArray : public std::vector<void*> {
public:
    void DeleteAll(char freeStorage);
};
}

// FUNCTION: 0x00699560
void ECBase::ECDynArray<unk_ptr>::DeleteAll(char freeStorage)
{
    unsigned int count = (unsigned int)size();
    for (unsigned int i = 0; i < count; ++i) {
        void* p = (*this)[i];
        if (p != 0) {
            operator delete(p);
        }
    }
    if (freeStorage) {
        clear();
        std::vector<void*>().swap(*this);
    } else {
        resize(0, 0);
    }
}
