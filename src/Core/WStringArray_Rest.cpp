#include "WStringArray.h"
#include "ECBase/ECDynArray.h"

void __stdcall __ehvec_ctor(void *ptr, unsigned int size, int count, void(__thiscall *ctor)(void *),
                            void(__thiscall *dtor)(void *));

void *operator new[](unsigned int size);

void operator delete[](void *p);

void __stdcall __ehvec_dtor(void *ptr, unsigned int size, int count, void(__thiscall *dtor)(void *));

// FUNCTION: 0x00802220
void __fastcall WStringVector_DefaultConstruct(ECBase::ECDynArray<ECBase::ECString> *array)
{
    array->ECBase::ECDynArray<ECBase::ECString>::ECDynArray(0);
}
