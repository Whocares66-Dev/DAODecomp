#include <string.h>

void* operator_new(unsigned int size);
void operator_delete(void* p);
void* __cdecl memset(void* dst, int value, size_t count);

namespace Core {
class PointerArray {
public:
    void Free();
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void Resize(unsigned int count);
    T* first;
    unsigned int last;
};
}

// FUNCTION: 0x00652430
void ECBase::ECDynArray<float>::Resize(unsigned int count)
{
    if (count > 0) {
        float* dst = new float[count]();
        unsigned int n = count < last ? count : last;
        for (unsigned int i = 0; i < n; ++i) {
            dst[i] = first[i];
        }
        operator_delete(first);
        first = dst;
        last = count;
    } else {
        ((Core::PointerArray*)this)->Free();
    }
}
