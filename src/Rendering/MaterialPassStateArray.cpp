#include "Graphics/MaterialPassStateArray.h"

// From src/Rendering/0x004F3500_Graphics_MaterialPassStateArray_Clear.cpp
// FUNCTION: 0x004F3500
#include "Multithreading/SynchSafePointer.h"
void Graphics::MaterialPassStateArray::Clear()
{
    if (this->data)
    {
        delete[] this->data;
    }
    this->data = 0;
    this->count = 0;
}

// FUNCTION: 0x004F3330
Graphics::MaterialPassStateArray::PassBinding::~PassBinding()
{
    reinterpret_cast<Multithreading::SynchSafePointer<void> &>(states).~SynchSafePointer();
}

// FUNCTION: 0x004F3780
Graphics::MaterialPassStateArray::~MaterialPassStateArray()
{
    Clear();
}

// FUNCTION: 0x004F4BC0
Graphics::MaterialPassStateArray::PassBinding::PassBinding() : pass(0)
{
    reinterpret_cast<Multithreading::SynchSafePointer<void> &>(states).SynchSafePointer::SynchSafePointer(0);
}

// From
// src/Rendering/0x004F4C20_Graphics_MaterialPassStateArray_MaterialPassStateArray.cpp
// FUNCTION: 0x004F4C20
Graphics::MaterialPassStateArray::MaterialPassStateArray(unsigned int count)
{
    this->data = 0;
    this->count = count;
    if (count > 0)
    {
        this->data = new Graphics::MaterialPassStateArray::PassBinding[count];
    }
}

// folded in the exe with Stub::GetDword_0x0 (0x004621C0)
void * Graphics::MaterialPassStateArray::GetDword_0x0()
{
    return data;
}
