#include "StringHandlePair.h"  // verified class header (tools/adopt.py)
#include "Math/VectorUA4f.h"

inline Resources::Resources(const Resources& other)
{
    ((Math::VectorUA4f*)this)->Math::VectorUA4f::VectorUA4f((const void*)&other);
}

// FUNCTION: 0x00542AB0
StringHandlePair::StringHandlePair(const std::wstring& name, const void* handle)
    : text(name), res(*(const Resources*)handle)
{
}
