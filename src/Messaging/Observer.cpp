#include "../../include/Messages/Observer.h"
namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
private:
    int unk0;
    int unk4;
};
}

extern int g_observerMutex;

extern void* g_graphics;


class Graphics {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1A(); virtual void vf1B();
    virtual void vf1C(); virtual void vf1D(); virtual void vf1E(); virtual void vf1F();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf2A(); virtual void vf2B();
    virtual void vf2C(); virtual void vf2D(); virtual void vf2E(); virtual void vf2F();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33();
    virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37();
    virtual void vf38(); virtual void vf39(); virtual void vf3A(); virtual void vf3B();
    virtual void vf3C();
    virtual bool vf3D();
};


// From src/Messaging/0x004E96B0_Messages_Observer_StopObserving.cpp
// FUNCTION: 0x004E96B0
void Messages::Observer::StopObserving(void* observable)
{
    Observable* piVar1 = static_cast<Observable*>(observable);
    if (observable != 0) {
        observed.VectorRemoveValue(observable);
        piVar1->RemoveObserver(this);
    }
}

// From src/Messaging/0x004E96E0_Messages_Observer_ObservableDestroyed.cpp
// FUNCTION: 0x004E96E0
void Messages::Observer::ObservableDestroyed(void* observable)
{
    observed.VectorRemoveValue(observable);
    OnNotifierDestroyed(observable);
}

// From src/Messaging/0x004E9710_Messages_Observer_Observer.cpp
// FUNCTION: 0x004E9710
Messages::Observer::Observer() : observed(0)
{
}

// From src/Messaging/0x004E9730_Messages_Observer_Observe.cpp
// FUNCTION: 0x004E9730
void Messages::Observer::Observe(void* observable)
{
    if (observable != 0) {
        static_cast<Observable*>(observable)->Slot1(this);
        if (observed.VectorIndexOf(&observable) == -1) {
            observed.push_back(&observable);
        }
    }
}

// From src/Messaging/0x004E9770_Messages_Observer_StopObservingAll.cpp
// FUNCTION: 0x004E9770
void Messages::Observer::StopObservingAll()
{
    Multithreading::ScopedLock lock(&g_observerMutex, false);
    if (g_graphics != 0) {
        if (((Graphics*)g_graphics)->vf3D()) {
            lock.Lock(-1);
        }
    }
    unsigned int i = 0;
    ECBase::ECDynArray<Messages::Observable*>* vec = &observed;
    while (i != observed.size()) {
        observed[i]->RemoveObserver(this);
        i = i + 1;
    }
    observed.Clear(false);
}

// From src/Messaging/0x004E9860_Messages_Observer_Observer.cpp
// FUNCTION: 0x004E9860
Messages::Observer::~Observer()
{
    StopObservingAll();
}

