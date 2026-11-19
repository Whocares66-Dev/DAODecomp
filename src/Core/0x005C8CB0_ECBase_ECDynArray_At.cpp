namespace EC {
class ChunkViewer;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + n);
    }
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    static int s_default[6];
};
}

// FUNCTION: 0x005C8CB0
void* ECBase::ECDynArray<EC::ChunkViewer*>::At(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}
