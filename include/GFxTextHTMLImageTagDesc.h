#pragma once
#include "GFxTextImageDesc.h"

struct GFxTextHTMLImageTagDesc : public GFxTextImageDesc {
public:
    virtual ~GFxTextHTMLImageTagDesc() throw();  // slot 0, 0x00986B10
    GFxTextHTMLImageTagDesc();
    int unk40,unk44,unk48,unk4C,unk50;
    unsigned char unk54;
};



