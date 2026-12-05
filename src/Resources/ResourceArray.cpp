#include "PCH/ResourcesPCH.h"
#include "ResourceArray.h"
#include <new>

#pragma inline_depth(5)
// FUNCTION: 0x004D0C80
void ResourceArray::Clear(bool destroy)
{
    if (destroy)
    {
        vec.erase(vec.begin(), vec.end());
        std::vector<Resource>().swap(vec);
        return;
    }
    if (!vec.empty())
    {
        vec.resize(0);
    }
}
