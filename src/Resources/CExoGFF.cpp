// Local declarations use the engine string family called by this translation unit.

#include "../../include/ECBase/ECString.h"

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
    CResGFF(unsigned short, const ECBase::ECString&, void*);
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
    ECBase::ECString name;  // +0xB4
    int unkD0;
    int unkD4;  // allocation size 0xD8
};

namespace ECFileAccess {
struct Aliases { static unsigned int Get(); };
}

class String : public ECBase::ECString { public: ECBase::ECString ToUpperAscii(); };

class ECResMan { public: String GetExtensionForType(const unsigned int&); };

#include <stddef.h>
namespace {
typedef CExoGFF StdLayoutClass0;
typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0xB4 ? 1 : -1];
typedef char StdOffset0_unkD0[offsetof(StdLayoutClass0, unkD0) == 0xD0 ? 1 : -1];
}

// From src/Resources/0x00A38860_CExoGFF_CExoGFF.cpp
// FUNCTION: 0x00A38860
CExoGFF::~CExoGFF() {
}

// From src/Resources/0x00A388F0_CExoGFF_CExoGFF.cpp
// FUNCTION: 0x00A388F0
CExoGFF::CExoGFF(void* filename, unsigned short type)
 : CResGFF(type, ((ECResMan*)ECFileAccess::Aliases::Get())->GetExtensionForType((unsigned int)type).ToUpperAscii().c_str(), filename)
{
 resRef.CopyLowered(filename);
 unkD0 = 0;
}

