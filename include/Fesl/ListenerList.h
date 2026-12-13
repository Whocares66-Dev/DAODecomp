#pragma once

#include "Fesl/FeslUnknown_00442DD0.h"

namespace Fesl
{

// 0x00433970 constructs this object twice, at +0x08 and +0x48.
// The vftable 0x00AE52EC has one slot and no RTTI.
class ListenerList
{
    // Infer each argument type from the listener method so that a caller may
    // pass a value implicitly convertible to the declared parameter type.
    template <class T> struct ArgumentType
    {
        typedef T Type;
    };

  public:
    ListenerList()
    {
        extraEntry = 0;
        dispatchDepth = 0;
    }
    // Scalar deleting destructor at 0x00433920.
    virtual ~ListenerList() throw()
    {
        entries.clear();
    }

    template <class Listener> void Notify(void (Listener::*callback)())
    {
        void **end = entries.end();
        ++dispatchDepth;
        for (void **entry = entries.begin(); entry != end; ++entry)
        {
            if (*entry)
                (static_cast<Listener *>(*entry)->*callback)();
        }
        if (extraEntry)
            (static_cast<Listener *>(extraEntry)->*callback)();
        --dispatchDepth;
    }

    template <class Listener, class Argument>
    void Notify1(void (Listener::*callback)(Argument), typename ArgumentType<Argument>::Type argument)
    {
        void **end = entries.end();
        ++dispatchDepth;
        for (void **entry = entries.begin(); entry != end; ++entry)
        {
            if (*entry)
                (static_cast<Listener *>(*entry)->*callback)(argument);
        }
        if (extraEntry)
            (static_cast<Listener *>(extraEntry)->*callback)(argument);
        --dispatchDepth;
    }

    template <class Listener, class A, class B, class C>
    void Notify3(void (Listener::*callback)(A, B, C), typename ArgumentType<A>::Type a,
                 typename ArgumentType<B>::Type b, typename ArgumentType<C>::Type c)
    {
        void **end = entries.end();
        ++dispatchDepth;
        for (void **entry = entries.begin(); entry != end; ++entry)
        {
            if (*entry)
                (static_cast<Listener *>(*entry)->*callback)(a, b, c);
        }
        if (extraEntry)
            (static_cast<Listener *>(extraEntry)->*callback)(a, b, c);
        --dispatchDepth;
    }

    unsigned GetCount() const; // 0x00433250

    template <class Listener, class First, class Second>
    void Notify2(void (Listener::*callback)(First, Second), typename ArgumentType<First>::Type first,
                 typename ArgumentType<Second>::Type second)
    {
        void **end = entries.end();
        ++dispatchDepth;
        for (void **entry = entries.begin(); entry != end; ++entry)
        {
            if (*entry)
                (static_cast<Listener *>(*entry)->*callback)(first, second);
        }
        if (extraEntry)
            (static_cast<Listener *>(extraEntry)->*callback)(first, second);
        --dispatchDepth;
    }

    void Add(void *value); // 0x00440390

    InlinePtrVector entries;
    void *extraEntry;
    unsigned dispatchDepth;
};

} // namespace Fesl
