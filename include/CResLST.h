#pragma once

#include "Resources.h"
#include "ResRef.h"

class CResRef;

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
    // the GFF readers (CResGFF's own members, 0x00A361B0..0x00A37130)
    int GetRootStruct(unsigned*);
    int GetList(void*, unsigned*, char*);
    unsigned GetListCount(void*);
    int GetListElement(unsigned*, void*, unsigned);
    unsigned ReadFieldDWORD(void*, char*, int*, unsigned);
    ResRef ReadFieldCResRef(void*, char*, int*, const CResRef&);
};

class CResLST : public CResGFF {
public:
    CResLST(ResRef* arg);
    // no destructor of its own: ~CSAreaList calls CResGFF::~CResGFF (0x00A36130) directly
};
