#include "GFxImageFileInfoKeyData.h"

// From src/ThirdParty_Scaleform/0x0097AD70_FUN_0097AD70.cpp
// FUNCTION: 0x0097AD70
GFxImageFileInfoKeyData::GFxImageFileInfoKeyData(Ref *a, Ref *b, Ref *c) throw()
{
    unk10 = 0;
    unk14 = 0;
    _ReadWriteBarrier();
    unk18 = 0;
    SetRefCountMode(1);
    if (a)
        a->ops->add(a);
    if (unk18)
        unk18->ops->release(unk18, 0);
    unk18 = a;
    if (b)
        b->ops->add(b);
    if (unk10)
        unk10->ops->release(unk10, 0);
    unk10 = b;
    if (c)
        c->ops->add(c);
    if (unk14)
        unk14->ops->release(unk14, 0);
    unk14 = c;
}

// Inlined into the deleting destructor 0x0097AF50: the three references in
// reverse order.
GFxImageFileInfoKeyData::~GFxImageFileInfoKeyData() throw()
{
    if (unk18)
        unk18->ops->release(unk18, 0);
    if (unk14)
        unk14->ops->release(unk14, 0);
    if (unk10)
        unk10->ops->release(unk10, 0);
}
