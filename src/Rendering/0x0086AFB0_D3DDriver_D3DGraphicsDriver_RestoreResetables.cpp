extern "C" void __cdecl _invalid_parameter_noinfo();

struct IDirect3DDevice9;

namespace D3DDriver {
class D3DGraphicsDriver;
class D3DResetable;
}

namespace D3DDriver {

class D3DResetable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnDeviceReset(IDirect3DDevice9* device);
};

class D3DStateCache {
public:
    void Reset(D3DGraphicsDriver* drv);
};

}

namespace std {
template<class T> class vector {
public:
    T* first;
    T* last;
    static T s_default;
    unsigned int size() const {
        if (first == 0) return 0;
        return (unsigned int)(last - first);
    }
    T& operator[](unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& At(unsigned int i) {
        if (i < size()) return (*this)[i];
        return s_default;
    }
};
}

namespace D3DDriver {

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;                   // +0x100
    int pad1[(0x174 - 0x104) / 4];
    int pad174;
    std::vector<D3DResetable*> resetables;      // +0x178 (first), +0x17C (last)
    int pad2[(0x1ac - 0x180) / 4];
    D3DStateCache stateCache;                   // +0x1AC
    void RestoreResetables();
};
}

// FUNCTION: 0x0086AFB0
void D3DDriver::D3DGraphicsDriver::RestoreResetables()
{
    if (device != 0) {
        unsigned int count = resetables.size();
        for (unsigned int i = 0; i < count; ++i) {
            resetables.At(i)->OnDeviceReset(device);
        }
        stateCache.Reset(this);
    }
}
