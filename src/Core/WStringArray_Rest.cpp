#include "WStringArray.h"
#include "ECBase/ECDynArray.h"

template <> ECBase::ECDynArray<ECBase::ECString>::ECDynArray(unsigned int);

void __stdcall __ehvec_ctor(void *ptr, unsigned int size, int count, void(__thiscall *ctor)(void *),
                            void(__thiscall *dtor)(void *));

void *operator new[](unsigned int size);

void operator delete[](void *p);

void __stdcall __ehvec_dtor(void *ptr, unsigned int size, int count, void(__thiscall *dtor)(void *));

// From src/Core/0x007CD750_WStringArray_WStringArray.cpp
// FUNCTION: 0x007CD750
WStringArray::WStringArray(unsigned int count)
{
    this->items = 0;
    this->count = count;
    if (count > 0)
    {
        this->items = new ECBase::ECString[count];
    }
}

// FUNCTION: 0x00802220
void __fastcall WStringVector_DefaultConstruct(ECBase::ECDynArray<ECBase::ECString> *array)
{
    array->ECBase::ECDynArray<ECBase::ECString>::ECDynArray(0);
}
