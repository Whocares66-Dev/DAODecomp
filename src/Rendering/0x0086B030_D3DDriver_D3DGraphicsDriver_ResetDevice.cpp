#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
// Each header carries a partial declaration of the driver used by its class.
#define D3DGraphicsDriver ResetableDriverView
#include "D3DDriver/D3DResetable.h"  // verified class header (tools/adopt.py)
#undef D3DGraphicsDriver
#define D3DGraphicsDriver UmbraDriverView
#define D3DStateCache UmbraStateCacheView
#include "D3DDriver/D3DUmbraRenderer.h"  // verified class header (tools/adopt.py)
#undef D3DStateCache
#undef D3DGraphicsDriver
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <windows.h>
#include <d3d9.h>


namespace D3DDriver { class D3DGraphicsDriver; }

namespace std {
template<> class vector<D3DDriver::D3DResetable*> {
public:
    static D3DDriver::D3DResetable* s_default;
};
}



namespace D3DDriver {

class D3DStateCache {
public:
    void Reset(D3DGraphicsDriver* driver);
};

class D3DGraphicsDriver {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void ApplyWindowStyle();
    virtual void vf1A8(IDirect3DDevice9* dev);

    bool ResetDevice();

    // These two reset slots receive the device on the stack in this build.
    typedef void (__thiscall *ResetCallback)(D3DResetable*, IDirect3DDevice9*);

    __forceinline int ResetableCount() { return first == 0 ? 0 : ((int)last - (int)first) >> 2; }
    __forceinline D3DResetable** ResetableAt(unsigned i)
    {
        D3DResetable** q = first; if (q) { unsigned n=last-q; if (i < n) { _ReadWriteBarrier(); return q+i; } } return &std::vector<D3DResetable*>::s_default;
    }

    char pad0[0xfc];
    IDirect3DDevice9* device;              // +0x100
    char pad1[0x12c - 0x104];
    void* parameterCopy;                   // +0x12c
    char pad2[0x174 - 0x130];
    int unk174;
    D3DResetable** first;                  // +0x178
    D3DResetable** last;                   // +0x17c
    char pad3[0x184 - 0x180];
    int resetablesMutex[8];                // +0x184
    char pad4[0x1ac - 0x1a4];
    D3DStateCache stateCache;              // +0x1ac
    char pad5[0x735c - 0x1ad];
    bool inScene;                          // +0x735c
    char pad6[0x736c - 0x735d];
    D3DUmbraRenderer* umbraRenderer;       // +0x736c
};
}

// FUNCTION: 0x0086B030
bool D3DDriver::D3DGraphicsDriver::ResetDevice()
{
    IDirect3DDevice9* dev = device;
    inScene = false;
    if (dev == 0)
        return false;
    Multithreading::ScopedLock lock(resetablesMutex, false);
    lock.Lock(-1);
    unsigned n = ResetableCount();
    for (unsigned i = 0; i < n; ++i) {
        D3DResetable* r = *ResetableAt(i);
        (*reinterpret_cast<ResetCallback**>(r))[1](r, device);
    }
    if (umbraRenderer != 0)
        umbraRenderer->ReleaseResources((int)device);
    int hr = dev->TestCooperativeLevel();
    while (hr != (int)0x88760869 && hr != 0) {
        Sleep(100);
        hr = dev->TestCooperativeLevel();
    }
    D3DPRESENT_PARAMETERS* params = (D3DPRESENT_PARAMETERS*)((char*)parameterCopy + 0x10); dev->Reset(params);
    vf1A8(dev);
    unsigned m = ResetableCount();
    for (unsigned j = 0; j < m; ++j) {
        D3DResetable* r = *ResetableAt(j);
        (*reinterpret_cast<ResetCallback**>(r))[2](r, device);
    }
    lock.Unlock();
    if (umbraRenderer != 0)
        umbraRenderer->RecreateQueries((int)device);
    stateCache.Reset(this);
    ApplyWindowStyle();
    return true;
}

