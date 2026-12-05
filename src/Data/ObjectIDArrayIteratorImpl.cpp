#include "PCH/DataPCH.h"
#include "ObjectIDArrayIteratorImpl.h"

void __cdecl _invalid_parameter_noinfo();

#include "CCObject.h"

#include "CClientExoApp.h"

namespace SmartData
{
class NullAttribute;
extern NullAttribute g_nullAttribute;
} // namespace SmartData

// From src/Data/0x00631A60_ObjectIDArrayIteratorImpl_GetValue.cpp
// FUNCTION: 0x00631A60
void *ObjectIDArrayIteratorImpl::GetValue()
{
    CCObject *o = g_clientExoApp->GetObjectById((*arr)[index]);
    if (o != 0)
    {
        return (char *)o + 0x34;
    }
    return &SmartData::g_nullAttribute;
}

ObjectIDArrayIteratorImpl::ObjectIDArrayIteratorImpl()
{
}

// The exe's slots 1-3 are the shared stubs (0x007268B0, 0x007267D0, 0x007B51E0): the linker folds these.
void ObjectIDArrayIteratorImpl::MoveNext()
{
    ++index;
}

bool ObjectIDArrayIteratorImpl::IsValid()
{
    return index >= 0 && index < (int)arr->size();
}

unsigned int ObjectIDArrayIteratorImpl::GetKey()
{
    return index;
}
