#pragma once

#define DAO_GFF_WSTRING_OPERATIONS
#include "ECBase/ECString.h"

struct ResRefBuffer { char data[65]; };

class CResRef {
public:
    char data[65];
    CResRef() {}
    __forceinline CResRef(const char* s) { FromCString((char*)s); }
    CResRef(void* wstring);
    void* FromCString(char* name);
    ResRefBuffer CopyLowered(void*);
};

class CResGFF {
public:
    virtual ~CResGFF();
    CResGFF(unsigned short, const std::wstring&, void*);
    int pad[(0x5c - 4) / 4];
    int field5c;
    int pad60[2];
    int GetRootStruct(unsigned int*);
    CResRef resRef;
    char padA9[0xB];
    unsigned int GetStructType(unsigned int* structHandle);
    int GetList(void* outList, unsigned int* structHandle, char* label);
    unsigned int GetListCount(void* list);
    int GetListElement(unsigned int* outStruct, void* list, unsigned int index);
    int ReadFieldINT(unsigned int* structHandle, char* label, int* success, int defaultValue);
    CResRef ReadFieldCResRef(void* structRef, char* label, int* success, const CResRef& defaultValue);
};

class CExoGFF : public CResGFF {
public:
    virtual ~CExoGFF();  // slot 0, 0x00A388D0
    CExoGFF(void*, unsigned short);
    std::wstring name;  // +0xB4
    int unkD0;
    int unkD4;  // allocation size 0xD8
};

