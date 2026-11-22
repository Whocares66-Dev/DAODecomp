#include "../../include/Messages/Observer.h"
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
// VC8 intrin.h and the Platform SDK disagree on volatile for these intrinsics.
#define _interlockedbittestandset _dao_intrin_bittestandset
#define _interlockedbittestandreset _dao_intrin_bittestandreset
#include "Graphics.h"  // verified class header (tools/adopt.py)
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
namespace Multithreading {

}

extern int g_observerMutex;

extern Graphics* g_graphics;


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
        if (((bool (__thiscall*)(Graphics*))(*(void***)g_graphics)[0x3D])(g_graphics)) {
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

