extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
struct AddInItem {
    int pad[0x74];
};

template<class T> class ECDynArray {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& ElementAt(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    void* At(unsigned int index);
    int pad0;
    T* first;
    T* last;
    static T s_default;
};
}

// FUNCTION: 0x004AA9A0
void* ECBase::ECDynArray<ECBase::AddInItem>::At(unsigned int index)
{
    AddInItem* result; if (index < size()) result = &ElementAt(index); else result = &s_default; return result;
}
