#pragma once
#include "Core/PointerArray.h"

inline __declspec(noinline) void Core::PointerArray::Free()
{
    ::operator delete(data);
    data = 0;
    count = 0;
}
