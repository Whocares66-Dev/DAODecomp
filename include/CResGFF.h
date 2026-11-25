#pragma once

#include <string.h>
#include "ECBase/ECString.h"
class CResRef;
#include "ResRef.h"

// CResGFF: the GFF resource reader, base of CResIFO and CResARE. One definition, shared by both.
// sizeof 0xB4: CCArea holds a CResARE from +0x18 to its SEffectsHolder base at +0xCC, and the CResARE constructor
// 0x0067A4C0 (like CResIFO's 0x005FE2E0) stores only its vftable and the 4-character type at +0x58 inside this class
// after CResGFF::CResGFF 0x00A37AB0, so a CResARE adds no members of its own.
class CResGFF {
public:
    CResGFF(unsigned short resType, const ECBase::ECString& fileType, ResRef* name);
    virtual ~CResGFF();
    int GetRootStruct(unsigned*);
    int GetList(void*, unsigned*, char*);
    int GetListCount(void*);
    int GetListElement(unsigned*, void*, unsigned);
    int GetStruct(int*, unsigned*, char*);
    unsigned GetStructType(unsigned*);  // 0x00A36960 (ghidra_fixes: __thiscall, one argument)
    unsigned char ReadFieldBYTE(unsigned*, char*, int*, unsigned char);
    unsigned ReadFieldDWORD(void*, char*, int*, unsigned);
    int ReadFieldINT(unsigned*, char*, int*, int);
    float ReadFieldFLOAT(unsigned*, char*, int*, float);
    ResRef ReadFieldCResRef(void*, char*, int*, const CResRef&);
    ECBase::ECString ReadFieldCExoString(unsigned*, char*, int*, const ECBase::ECString&);
    void ReadFieldVOID(unsigned*, void*, int, char*, int*, void*);
    // The copy constructor copies through +0xB0; the resource is at +0xAC.
    char pad0[0xB4 - 4];
};
