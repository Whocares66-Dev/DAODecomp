#include <d3d9.h>
// The resetable header also declares a registration-only driver interface.
#define D3DGraphicsDriver D3DGraphicsDriverResetableRegistration
#include "D3DDriver/D3DResetable.h"
#undef D3DGraphicsDriver
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int proxy;
    T* first;
    T* last;
    T* end;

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
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29();
    virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34();
    virtual void Slot35(); virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43(); virtual void Slot44();
    virtual void Slot45(); virtual void Slot46(); virtual void Slot47(); virtual void Slot48(); virtual void Slot49();
    virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53(); virtual void Slot54();
    virtual void Slot55(); virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59();
    virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63(); virtual void Slot64();
    virtual void Slot65(); virtual void Slot66(); virtual void Slot67(); virtual void Slot68(); virtual void Slot69();
    virtual void Slot70(); virtual void Slot71(); virtual void Slot72(); virtual void Slot73(); virtual void Slot74();
    virtual void Slot75(); virtual void Slot76(); virtual void Slot77(); virtual void Slot78(); virtual void Slot79();
    virtual void Slot80(); virtual void Slot81(); virtual void Slot82(); virtual void Slot83(); virtual void Slot84();
    virtual void Slot85(); virtual void Slot86(); virtual void Slot87(); virtual void Slot88(); virtual void Slot89();
    virtual void Slot90(); virtual void Slot91(); virtual void Slot92(); virtual void Slot93(); virtual void Slot94();
    virtual void Slot95(); virtual void Slot96(); virtual void Slot97(); virtual void Slot98(); virtual void Slot99();
    virtual void Slot100(); virtual void Slot101(); virtual void Slot102();
    virtual void ReleaseResetables(bool unused);
    virtual void RestoreResetables();
    virtual void ApplyWindowStyle();

    int pad0[(0x100 - 4) / 4];
    IDirect3DDevice9* device;                   // +0x100
    int pad1[(0x174 - 0x104) / 4];
    std::vector<D3DResetable*> resetables;      // +0x174
};

}

// FUNCTION: 0x0086AF30
void D3DDriver::D3DGraphicsDriver::ReleaseResetables(bool unused)
{
    unsigned int count = resetables.size();
    for (unsigned int i = 0; i < count; ++i) {
        resetables.At(i)->OnDeviceLost(reinterpret_cast<int>(device));
    }
    ApplyWindowStyle();
}
