#pragma once

#include <string.h>

namespace Fesl
{
// A listener's virtual slot named by its member pointer, handed to the listener lists' dispatchers
// (ListenerList::FUN_00433210 / FUN_00438090 / FUN_00437E20 / FUN_004380E0), which call every listener through it.
// The member pointer is the compiler's vcall thunk for the slot (mov eax,[ecx]; jmp [eax+slot*4]); the result
// converts to whatever callback type the dispatcher's declaration spells.
template <class Method> struct ListenerSlotRef
{
    Method method;

    template <class Callback> __forceinline operator Callback() const
    {
        Callback callback;
        memcpy(&callback, &method, sizeof(callback));
        return callback;
    }
};

template <class Method> __forceinline ListenerSlotRef<Method> ListenerSlot(Method method)
{
    ListenerSlotRef<Method> slot = {method};
    return slot;
}
} // namespace Fesl
