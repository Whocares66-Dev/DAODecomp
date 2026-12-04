#pragma once

#include "Fesl/FeslUnknown_00442DD0.h"
#include <intrin.h>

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
        entries.Reset();
        extraEntry = 0;
        dispatchDepth = 0;
    }
    // Scalar deleting destructor at 0x00433920.
    virtual __forceinline ~ListenerList() throw()
    {
        _ReadWriteBarrier();
        entries.last = entries.first;
    }

    void Notify(Callback callback); // 0x00433210
    template <class Listener> __declspec(noinline) void Notify(void (Listener::*callback)())
    {
        void **end = entries.last;
        ++dispatchDepth;
        for (void **entry = entries.first; entry != end; ++entry)
            if (*entry)
                (static_cast<Listener *>(*entry)->*callback)();
        if (extraEntry)
            (static_cast<Listener *>(extraEntry)->*callback)();
        --dispatchDepth;
    }

    template <class Listener> __declspec(noinline) void Notify1(void (Listener::*callback)(int), int status)
    {
        void **end = entries.last;
        ++dispatchDepth;
        for (void **entry = entries.first; entry != end; ++entry)
            if (*entry)
                (static_cast<Listener *>(*entry)->*callback)(status);
        if (extraEntry)
            (static_cast<Listener *>(extraEntry)->*callback)(status);
        --dispatchDepth;
    }

    // The same folded body (0x00438090) for listener slots that take a pointer.
    template <class Listener, class Argument>
    __declspec(noinline) void Notify1(void (Listener::*callback)(Argument *), Argument *argument)
    {
        void **end = entries.last;
        ++dispatchDepth;
        for (void **entry = entries.first; entry != end; ++entry)
            if (*entry)
                (static_cast<Listener *>(*entry)->*callback)(argument);
        if (extraEntry)
            (static_cast<Listener *>(extraEntry)->*callback)(argument);
        --dispatchDepth;
    }

    template <class Listener, class A, class B, class C>
    __declspec(noinline) void Notify3(void (Listener::*callback)(A, B, C), A a, B b, C c)
    {
        void **end = entries.last;
        ++dispatchDepth;
        for (void **entry = entries.first; entry != end; ++entry)
            if (*entry)
                (static_cast<Listener *>(*entry)->*callback)(a, b, c);
        if (extraEntry)
            (static_cast<Listener *>(extraEntry)->*callback)(a, b, c);
        --dispatchDepth;
    }

    unsigned GetCount() const; // 0x00433250
    typedef void(__thiscall *Callback1)(void *, int);
    typedef void(__thiscall *Callback2)(void *, int, int);
    typedef void(__thiscall *Callback3)(void *, int, int, int);

    void Notify2(Callback2 callback, int a, int b); // 0x00437E20

    // The achievement-listener instantiation folds to the same 0x00437E20 body.
    template <class Listener, class Argument>
    __declspec(noinline) void Notify2(void (Listener::*callback)(Argument *, int), Argument *argument, int status)
    {
        void **end = entries.last;
        ++dispatchDepth;
        for (void **entry = entries.first; entry != end; ++entry)
            if (*entry)
                (static_cast<Listener *>(*entry)->*callback)(argument, status);
        if (extraEntry)
            (static_cast<Listener *>(extraEntry)->*callback)(argument, status);
        --dispatchDepth;
    }

    template <class Listener, class First, class Second>
    __declspec(noinline) void Notify2(void (Listener::*callback)(First *, Second *), First *first, Second *second)
    {
        void **end = entries.last;
        ++dispatchDepth;
        for (void **entry = entries.first; entry != end; ++entry)
            if (*entry)
                (static_cast<Listener *>(*entry)->*callback)(first, second);
        if (extraEntry)
            (static_cast<Listener *>(extraEntry)->*callback)(first, second);
        --dispatchDepth;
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
