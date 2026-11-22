#pragma once

#include <string.h>
#include "Resources.h"
#include "ResRef.h"

class CResGFF {
public:
    CResGFF(unsigned short resType, const std::wstring& fileType, ResRef* name);
    virtual ~CResGFF();
    // The copy constructor copies through +0xB0; the resource is at +0xAC.
    char pad0[0xB4 - 4];
};

class CResIFO : public CResGFF {
public:
    CResIFO(ResRef* arg);
    virtual ~CResIFO();
};
