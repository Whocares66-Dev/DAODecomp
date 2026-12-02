// The original translation unit of the object 0x004F4D90..0x004F5080 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Graphics/TextureParameterMap.h"
#include "Graphics/MaterialPassStateArray.h"

// FUNCTION: 0x004F4D90
Graphics::TextureParameterMap::TextureParameterMap(Multithreading::SynchSafePointer<int> handle_object)
{
    defaultValue.operator=((ResourceHandle *)&handle_object);
}

// FUNCTION: 0x004F4E30
Graphics::TextureParameterMap::~TextureParameterMap()
{
}

// FUNCTION: 0x005027B0
Graphics::TextureParameterMap &Graphics::TextureParameterMap::operator=(const TextureParameterMap &other)
{
    if (this != &other)
    {
        std::map<unsigned int, Multithreading::SynchSafePointer<int> >::operator=(other);
        defaultKey = other.defaultKey;
        defaultValue.ptr = other.defaultValue.ptr;
    }
    return *this;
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
