#include <d3d9.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    static T s_default;
    inline T* const& begin() const { return first; }
    unsigned int size() const { return (first == 0) ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned pos) {
        if (!(pos < size()))
            _invalid_parameter_noinfo();
        return first[pos];
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    __forceinline T& at(unsigned i) {
        if (i < this->size())
            return std::vector<T>::operator[](i);
        return this->s_default;
    }
    void Clear(bool freeMemory);
};
}

struct D3DDSMSConflict;
struct D3DDeviceCombo {
    int pad0[5];
    std::vector<unsigned int> unk14;
    std::vector<unsigned int> unk24;
    std::vector<int> unk34;
    std::vector<int> unk44;
    std::vector<D3DDSMSConflict> unk54;
};



class D3DDeviceInfo {
public:
    int unk0;
    D3DDEVTYPE DevType;
    D3DCAPS9 Caps;
    ECBase::ECDynArray<D3DDeviceCombo*> combos;
    ~D3DDeviceInfo();
};

// FUNCTION: 0x0086D560
D3DDeviceInfo::~D3DDeviceInfo()
{
    unsigned int count = combos.size();
    for (unsigned int i = 0; i < count; ++i) {
        D3DDeviceCombo* p = combos.at(i);
        delete p;
    }
    combos.Clear(false);
}
