#pragma once

#include <xstring>

class CResGFF {
public:
    virtual ~CResGFF() {}
    int GetStruct(void* outStruct, void* structHandle, const char* label);
    int ReadFieldINT(void* structHandle, const char* label, int* success, int defaultValue);
    int pad[0x15];
    CResGFF(unsigned short resType, const std::wstring& fileType, void* name);
    int GetList(void* outList, unsigned int* structHandle, char* label);
    unsigned int GetListCount(void* volatile list);
    int GetListElement(unsigned int* outStruct, unsigned int* list, unsigned int index);
    unsigned int GetStructType(unsigned int* structHandle);
};

class CResARE : public CResGFF {
public:
    CResARE(void* arg);
    virtual ~CResARE() {}
    int pad[0x17];
};

