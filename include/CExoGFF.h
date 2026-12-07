#pragma once

#include "ECBase/ECString.h"
#include "CResRef.h"
#include "ResRef.h"
#include "CResGFF.h"

class CExoGFF : public CResGFF
{
  public:
    virtual ~CExoGFF(); // slot 0, 0x00A388D0
    CExoGFF(const ResRef *filename, unsigned short);
    ECBase::ECString name; // +0xB4
    int unkD0;
    int unkD4; // allocation size 0xD8
};
