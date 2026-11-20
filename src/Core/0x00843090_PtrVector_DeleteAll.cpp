#include <vector>

namespace ECMemory { void __cdecl operator_delete(void* p); }

class PtrVector : public std::vector<void*> {
public:
    void DeleteAll(unsigned char release);
};

// FUNCTION: 0x00843090
void PtrVector::DeleteAll(unsigned char release)
{
    size_t n = size();
    for (size_t i = 0; i < n; ++i)
    {
        void* p = (*this)[i];
        ECMemory::operator_delete(p);
    }
    if (release) {
        clear();
        std::vector<void*> tmp;
        tmp.swap(*this);
    } else {
        resize(0, 0);
    }
}
