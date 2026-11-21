#include "../../include/ObjectIDArrayIteratorImpl.h"

void __cdecl _invalid_parameter_noinfo();

class CCObject {
public:
    virtual void vfunc0();
};

class CClientExoApp {
public:
    int pad0[0xcc / 4];
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace SmartData {
extern int g_nullAttribute;
}

// From src/Data/0x00631A60_ObjectIDArrayIteratorImpl_GetValue.cpp
// FUNCTION: 0x00631A60
void* ObjectIDArrayIteratorImpl::GetValue()
{
    CCObject* o = g_clientExoApp->GetObjectById((*arr)[index]);
    if (o != 0) {
        return (char*)o + 0x34;
    }
    return &SmartData::g_nullAttribute;
}

ObjectIDArrayIteratorImpl::ObjectIDArrayIteratorImpl() {}

