namespace ECBase {
struct Element80 {
    int pad[20];
};

template<class T> class ECDynArray {
public:
    void* At(unsigned int i);
    static void __stdcall RemoveAt(unsigned int index, void* array);
    int unk0;
    int unk4;
};
}

namespace GraphicsStructures {
template<class T> class Array {
public:
    void SetSize(unsigned int n);
    int unk0;
    int unk4;
};
}

extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

// FUNCTION: 0x005404E0
void __stdcall ECBase::ECDynArray<ECBase::Element80>::RemoveAt(unsigned int index, void* array)
{
    ECBase::ECDynArray<ECBase::Element80>* a = (ECBase::ECDynArray<ECBase::Element80>*)array;
    unsigned int n = a->unk4 - 1;
    if (index != n) {
        memmove(a->At(index), a->At(index + 1), (a->unk4 - index) * 0x50 - 0x50);
    }
    ((GraphicsStructures::Array<int>*)a)->SetSize(n);
}
