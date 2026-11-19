void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);

namespace Core {
struct PointerArray {
    void Free();
};
}

struct FixedArray {
    void Resize(unsigned int count);
    unsigned int* _Data;
    unsigned int _Count;
};

// FUNCTION: 0x007CB2F0
void FixedArray::Resize(unsigned int count)
{
    if (count > 0) {
        unsigned int* dst = new unsigned int[count]();
        unsigned int n = _Count;
        if (count < _Count) n = count;
        unsigned int i = 0;
        if (n > 0) {
            do {
                dst[i] = _Data[i];
                ++i;
            } while (i < n);
        }
        operator_delete(_Data);
        _Data = dst;
        _Count = count;
    } else {
        ((Core::PointerArray*)this)->Free();
    }
}
