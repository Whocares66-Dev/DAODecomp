#pragma once

#include "Resources.h"
#include "ResRef.h"

class CResGFF {
public:
    CResGFF(unsigned short resType, const ECBase::ECString& fileType, ResRef* name);
    virtual ~CResGFF();
    int unk4[0x54 / 4];
    unsigned int fileType58;
    int unk5C;
    int unk60;
    int unk64;
    ResRef ref68;
    char padA9[3];
    Resources resourceAC;
    int unkB0;
};

class CResLST : public CResGFF {
public:
    CResLST(ResRef* arg);
    virtual ~CResLST();
};
