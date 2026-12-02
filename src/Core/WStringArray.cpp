// The original translation unit of the object 0x007CECE0..0x007CF2D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "WStringArray.h"
#include "ECBase/ECDynArray.h"

template <> ECBase::ECDynArray<ECBase::ECString>::ECDynArray(unsigned int);

void __stdcall __ehvec_ctor(void *ptr, unsigned int size, int count, void(__thiscall *ctor)(void *),
                            void(__thiscall *dtor)(void *));

void *operator new[](unsigned int size);

void operator delete[](void *p);

void __stdcall __ehvec_dtor(void *ptr, unsigned int size, int count, void(__thiscall *dtor)(void *));

#include "DoubleArray.h"

namespace ECMemory
{
void __cdecl Free(void *p);

}

#include "Core/PointerArray.h"

// From src/Core/0x007CECE0_WStringArray_Clear.cpp
// FUNCTION: 0x007CECE0
void WStringArray::Clear()
{
    if (this->items)
    {
        delete[] this->items;
    }
    this->items = 0;
    this->count = 0;
}

// From src/Core/0x007CED20_WStringArray_Resize.cpp
// FUNCTION: 0x007CED20
void WStringArray::Resize(unsigned int count)
{
    if (count > 0)
    {
        ECBase::ECString *newItems = new ECBase::ECString[count];
        unsigned int n = this->count;
        if (count < n)
        {
            n = count;
        }
        for (unsigned int i = 0; i < n; ++i)
        {
            newItems[i] = this->items[i];
        }
        if (this->items)
        {
            delete[] this->items;
        }
        this->count = count;
        this->items = newItems;
    }
    else
    {
        Clear();
    }
}

// From src/Conversation/0x007CEE60_DoubleArray_Resize.cpp
// FUNCTION: 0x007CEE60
void DoubleArray::Resize(unsigned int n)
{
    if (n > 0)
    {
        double *dst = new double[n]();
        unsigned int m = (n < count) ? n : count;
        for (unsigned int i = 0; i < m; ++i)
        {
            dst[i] = data[i];
        }
        ECMemory::Free(data);
        data = dst;
        count = n;
    }
    else
    {
        ((Core::PointerArray *)this)->Free();
    }
}
