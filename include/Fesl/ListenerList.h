#pragma once

#include "Fesl/FeslUnknown_00442DD0.h"
#include "dao_vc8_intrin.h"
#include <string.h>

namespace Fesl
{

// 0x00433970 constructs this object twice, at +0x08 and +0x48.
// The vftable 0x00AE52EC has one slot and no RTTI.
class ListenerList
{
  public:
    typedef void(__thiscall *Callback)(void *);

    __forceinline ListenerList()
    {
        extraEntry = 0;
        dispatchDepth = 0;
    }
    // Scalar deleting destructor at 0x00433920.
    virtual __forceinline ~ListenerList() throw()
    {
        _ReadWriteBarrier();
        entries.clear();
    }

    void Notify(Callback callback); // 0x00433210
    template <class Listener> inline void Notify(void (Listener::*callback)())
    {
        Callback fn;
        memcpy(&fn, &callback, sizeof(fn));
        Notify(fn);
    }

    template <class Listener> inline void Notify1(void (Listener::*callback)(int), int status)
    {
        Callback1 fn;
        memcpy(&fn, &callback, sizeof(fn));
        Notify1(fn, status);
    }

    // The same folded body (0x00438090) for listener slots that take a pointer.
    template <class Listener, class Argument>
    inline void Notify1(void (Listener::*callback)(Argument *), Argument *argument)
    {
        Callback1 fn;
        memcpy(&fn, &callback, sizeof(fn));
        Notify1(fn, (int)argument);
    }

    template <class Listener, class A, class B, class C>
    inline void Notify3(void (Listener::*callback)(A, B, C), A a, B b, C c)
    {
        Callback3 fn;
        memcpy(&fn, &callback, sizeof(fn));
        Notify3(fn, (int)a, (int)b, (int)c);
    }

    unsigned GetCount() const; // 0x00433250
    typedef void(__thiscall *Callback1)(void *, int);
    typedef void(__thiscall *Callback2)(void *, int, int);
    typedef void(__thiscall *Callback3)(void *, int, int, int);

    void Notify2(Callback2 callback, int a, int b); // 0x00437E20

    // The achievement-listener instantiation folds to the same 0x00437E20 body.
    template <class Listener, class Argument>
    inline void Notify2(void (Listener::*callback)(Argument *, int), Argument *argument, int status)
    {
        Callback2 fn;
        memcpy(&fn, &callback, sizeof(fn));
        Notify2(fn, (int)argument, status);
    }

    template <class Listener, class First, class Second>
    inline void Notify2(void (Listener::*callback)(First *, Second *), First *first, Second *second)
    {
        Callback2 fn;
        memcpy(&fn, &callback, sizeof(fn));
        Notify2(fn, (int)first, (int)second);
    }

    void Notify1(Callback1 callback, int arg);             // 0x00438090
    void Notify3(Callback3 callback, int a, int b, int c); // 0x004380E0
    void Add(void *value);                                 // 0x00440390

    InlinePtrVector entries;
    void *extraEntry;
    unsigned dispatchDepth;
};

typedef char FeslUnknown_00433210_extra_entry_offset[offsetof(ListenerList, extraEntry) == 0x38 ? 1 : -1];
typedef char FeslUnknown_00433210_size[sizeof(ListenerList) == 0x40 ? 1 : -1];

} // namespace Fesl
