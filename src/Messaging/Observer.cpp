#include "PCH/GUIPCH.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "ECBase/ECDynArray.h"
#include "Gff4/FlatFile.h"
#include "Multithreading/ScopedLock.h"
// VC8 intrin.h and the Platform SDK disagree on volatile for these intrinsics.
#define _interlockedbittestandset _dao_intrin_bittestandset
#define _interlockedbittestandreset _dao_intrin_bittestandreset
#include "Graphics.h"
#include "Eclipse/IGraphicsInternal.h"
#include "ECBase/ECDynArrayOps.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

// FUNCTION: 0x00ACEE10 `dynamic initializer for 'g_observerMutex''
// FUNCTION: 0x00AD58C0 `dynamic atexit destructor for 'g_observerMutex''
Multithreading::Mutex g_observerMutex(1, 0);

extern Eclipse::IGraphicsInternal *g_graphics;

static __forceinline unsigned CountObserved(const ECBase::ECDynArray<Messages::Observable *> &observed)
{
    return observed.RawFirst() == 0 ? 0 : (observed.RawLast() - observed.RawFirst());
}

static __forceinline Messages::Observable *&GetObserved(ECBase::ECDynArray<Messages::Observable *> &observed,
                                                        unsigned index)
{
    if (observed.RawFirst() == 0 || index >= CountObserved(observed))
        return ECBase::ECDynArray<Messages::Observable *>::s_default;
    Messages::Observable **volatile *data = &observed.RawFirstRef();
    return (*data)[index];
}

// From src/Messaging/0x004E96B0_Messages_Observer_StopObserving.cpp
// FUNCTION: 0x004E96B0
void Messages::Observer::StopObserving(Observable *observable)
{
    Observable *source = observable;
    if (source != 0)
    {
        observed.RemoveValue(observable);
        source->RemoveObserver(this);
    }
}

// From src/Messaging/0x004E96E0_Messages_Observer_ObservableDestroyed.cpp
// FUNCTION: 0x004E96E0
void Messages::Observer::ObservableDestroyed(Observable *observable)
{
    observed.RemoveValue(observable);
    OnNotifierDestroyed(observable);
}

// From src/Messaging/0x004E9710_Messages_Observer_Observer.cpp
// FUNCTION: 0x004E9710
Messages::Observer::Observer() : observed(0)
{
}

// From src/Messaging/0x004E9730_Messages_Observer_Observe.cpp
// FUNCTION: 0x004E9730
void Messages::Observer::Observe(Observable *observable)
{
    if (observable != 0)
    {
        observable->AddObserver(this);
        if (observed.IndexOf(observable) == -1)
        {
            observed.push_back(observable);
        }
    }
}

// From src/Messaging/0x004E9770_Messages_Observer_StopObservingAll.cpp
// FUNCTION: 0x004E9770
void Messages::Observer::StopObservingAll()
{
    Multithreading::ScopedLock lock(&g_observerMutex, false);
    if (g_graphics != 0)
    {
        if (g_graphics->GetByte_0x16C())
        {
            lock.Lock(-1);
        }
    }
    unsigned int i = 0;

    while (i != CountObserved(observed))
    {
        GetObserved(observed, i)->RemoveObserver(this);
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

// The exe shares this with other identical functions (0x00455850).
void Messages::Observer::OnNotifierDestroyed(void *)
{
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
