namespace Core {
struct PointerArray {
    void Free();
};
}

void __cdecl operator_delete(void* p);

struct Pair {
    unsigned int first;
    unsigned int second;
};

struct FixedArray {
    void Resize(unsigned int count);
    Pair* _Data;
    unsigned int _Count;
};

// FUNCTION: 0x007CB370
void FixedArray::Resize(unsigned int count)
{
    if (count > 0) {
        Pair* dst = new Pair[count]();
        unsigned int n = _Count;
        if (count < _Count) {
            n = count;
        }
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
