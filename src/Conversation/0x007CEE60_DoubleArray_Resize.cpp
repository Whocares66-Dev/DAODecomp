#include <string.h>

namespace ECMemory {
void __cdecl Free(void* p);
}

namespace Core {
class PointerArray {
public:
    void Free();
};
}

class DoubleArray {
public:
    double* data;
    unsigned int count;
    void Resize(unsigned int count);
};

// FUNCTION: 0x007CEE60
void DoubleArray::Resize(unsigned int n) {
    if (n > 0) {
        double* dst = new double[n]();
        unsigned int m = (n < count) ? n : count;
        for (unsigned int i = 0; i < m; ++i) {
            dst[i] = data[i];
        }
        ECMemory::Free(data);
        data = dst;
        count = n;
    } else {
        ((Core::PointerArray*)this)->Free();
    }
}
