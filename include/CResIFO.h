#pragma once

#include <string.h>
namespace std { class wstring; }
class CResRef;
#include "ResRef.h"

class CResGFF {
public:
    CResGFF(unsigned short resType, const std::wstring& fileType, ResRef* name);
    virtual ~CResGFF();
    int GetRootStruct(unsigned*);
    int GetList(void*, unsigned*, char*);
    int GetListCount(void*);
    int GetListElement(unsigned*, void*, unsigned);
    int GetStruct(int*, unsigned*, char*);
    unsigned char ReadFieldBYTE(unsigned*, char*, int*, unsigned char);
    unsigned ReadFieldDWORD(void*, char*, int*, unsigned);
    int ReadFieldINT(unsigned*, char*, int*, int);
    float ReadFieldFLOAT(unsigned*, char*, int*, float);
    ResRef ReadFieldCResRef(void*, char*, int*, const CResRef&);
    std::wstring ReadFieldCExoString(unsigned*, char*, int*, const std::wstring&);
    void ReadFieldVOID(unsigned*, void*, int, char*, int*, void*);
    // The copy constructor copies through +0xB0; the resource is at +0xAC.
    char pad0[0xB4 - 4];
};

class CResIFO : public CResGFF {
public:
    CResIFO(ResRef* arg);
    virtual ~CResIFO();
};
