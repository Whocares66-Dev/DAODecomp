extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector {
    T* first; T* last; T* end;
    void push_back(const T& v);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int alloc;
    T* first; T* last; T* end;
    static T s_default;
    unsigned int Size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& ElementAt(unsigned int n) { if (!(n < Size())) _invalid_parameter_noinfo(); return *(first + n); }
    T& operator[](unsigned int i)
    {
        if (i < Size())
            return ElementAt(i);
        return s_default;
    }
};
}

struct D3DDeviceInfo {
    int pad0[7];
    unsigned int behaviorFlags1C;
};

struct D3DDeviceCombo {
    int pad0[4];
    int isWindowed10;
    int pad1[0x44 / 4 - 5];
    std::vector<unsigned int> presentIntervalList;
};

class CD3DEnumeration {
public:
    int pad0[0x28 / 4];
    ECBase::ECDynArray<unsigned int> list28;
    void BuildPresentIntervalList(D3DDeviceInfo* pDeviceInfo, D3DDeviceCombo* pDeviceCombo);
};

// FUNCTION: 0x0086CD30
void CD3DEnumeration::BuildPresentIntervalList(D3DDeviceInfo* pDeviceInfo, D3DDeviceCombo* pDeviceCombo)
{
    unsigned int count = list28.Size();
    for (unsigned int i = 0; i < count; i++) {
        unsigned int pi = list28[i];
        if (pDeviceCombo->isWindowed10) {
            if (pi == 2 || pi == 4 || pi == 8)
                continue;
        }
        if (pi != 0 && !(pDeviceInfo->behaviorFlags1C & pi))
            continue;
        pDeviceCombo->presentIntervalList.push_back(pi);
    }
}
