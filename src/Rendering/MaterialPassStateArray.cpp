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

// From src/Rendering/0x004F4F70_Graphics_MaterialPassStateArray_Resize.cpp
// FUNCTION: 0x004F4F70
void Graphics::MaterialPassStateArray::Resize(unsigned int count)
{
    Graphics::MaterialPassStateArray::PassBinding *ptr = 0;
    if (count > 0)
    {
        ptr = new Graphics::MaterialPassStateArray::PassBinding[count];
        unsigned int n = this->count;
        if (count < n)
        {
            n = count;
        }
        for (unsigned int i = 0; i < n; ++i)
        {
            Graphics::MaterialPassStateArray::PassBinding *src = this->data;
            Graphics::MaterialPassStateArray::PassBinding *s = &src[i];
            ptr[i].pass = s->pass;
            ptr[i].states = s->states;
        }
        if (this->data)
        {
            delete[] this->data;
        }
        this->count = count;
        this->data = ptr;
    }
    else
    {
        this->Clear();
    }
}
