#pragma once
#include "GRefCountBase.h"

struct GMatrix2D { int fields[6]; void SetIdentity() throw(); };

struct GFxTextImageDesc : public GRefCountBase<GFxTextImageDesc> {
public:
    virtual ~GFxTextImageDesc() throw();  // slot 0, 0x00923040
    GFxTextImageDesc() throw();
    volatile int unk10;
    volatile int unk14;
    volatile int unk18;
    int unk1C;
    int unk20;
    int unk24;
    GMatrix2D matrix;
};




