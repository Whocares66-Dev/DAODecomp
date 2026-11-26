#include <LocString.h>

#include "Stub.h"
#include "SmartData/ObserverNotification.h"


class TlkString {};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};


template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00;
    int unk04;
    int unk08;
    void* Set(void* value);
};
}

// FUNCTION: 0x005DDF60
template <>
void* SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(void* value)
{
    char* self = (char*)this;
    LocString* d = (LocString*)(self + 0xc);
    if (d->operator!=(*(LocString*)value))
    {
        LocString* s = (LocString*)value;
        d->resolved = s->resolved;
        d->unk04 = s->unk04;
        d->text.operator=(s->text);
        d->b24 = s->b24;
        d->b25 = s->b25;
        d->b26 = s->b26;
        ((Stub*)(self + 4))->TailCallVirtual_0xC(this);
    }
    return this;
}
