#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)
// VC8 intrin.h and the Platform SDK disagree on volatile for these intrinsics.
#define _interlockedbittestandset _dao_intrin_bittestandset
#define _interlockedbittestandreset _dao_intrin_bittestandreset
#include "Graphics.h" // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

extern int g_observerMutex;

extern Eclipse::IGraphicsInternal *g_graphics;

// These operations are out of line in the game.
template <> std::vector<Messages::Observable *>::vector(size_type);
template <> void std::vector<Messages::Observable *>::_Tidy() throw();
template <> void std::vector<void *>::push_back(void *const &value); // 0x006F1340

__forceinline Messages::Observer::ObservedList::ObservedList(unsigned count) : std::vector<Observable *>(count)
{
}

// The address library identifies the game's default element as
// std::vector<Messages::Observable*>::s_default. VC8 has no such SDK member.
extern Messages::Observable *DAT_00C301BC;

__forceinline unsigned Messages::Observer::ObservedList::count() const
{
    return _Myfirst == 0 ? 0 : (unsigned)(((int)_Mylast - (int)_Myfirst) >> 2);
}

__forceinline Messages::Observable *&Messages::Observer::ObservedList::atOrDefault(unsigned index)
{
    if (_Myfirst == 0 || index >= count())
        return DAT_00C301BC;
    Observable **volatile *data = &_Myfirst;
    return (*data)[index];
}

// From src/Messaging/0x004E96B0_Messages_Observer_StopObserving.cpp
// FUNCTION: 0x004E96B0
void Messages::Observer::StopObserving(void *observable)
{
    Observable *source = static_cast<Observable *>(observable);
    if (observable != 0)
    {
        reinterpret_cast<ECBase::ECDynArray<void *> &>(observed).RemoveValue(observable);
        source->RemoveObserver(this);
    }
}

// From src/Messaging/0x004E96E0_Messages_Observer_ObservableDestroyed.cpp
// FUNCTION: 0x004E96E0
void Messages::Observer::ObservableDestroyed(void *observable)
{
    reinterpret_cast<ECBase::ECDynArray<void *> &>(observed).RemoveValue(observable);
    OnNotifierDestroyed(observable);
}

// From src/Messaging/0x004E9710_Messages_Observer_Observer.cpp
// FUNCTION: 0x004E9710
Messages::Observer::Observer() : observed(0)
{
}

// From src/Messaging/0x004E9730_Messages_Observer_Observe.cpp
// FUNCTION: 0x004E9730
void Messages::Observer::Observe(void *observable)
{
    if (observable != 0)
    {
        static_cast<Observable *>(observable)->AddObserver(this);
        if (reinterpret_cast<ECBase::ECDynArray<void *> &>(observed).IndexOf(observable) == -1)
        {
            reinterpret_cast<ECBase::ECDynArray<void *> &>(observed).push_back(observable);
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

    while (i != observed.count())
    {
        observed.atOrDefault(i)->RemoveObserver(this);
        i = i + 1;
    }
    reinterpret_cast<ECBase::ECDynArray<Observable *> &>(observed).Clear(false);
}

// From src/Messaging/0x004E9860_Messages_Observer_Observer.cpp
// FUNCTION: 0x004E9860
Messages::Observer::~Observer()
{
    StopObservingAll();
}
