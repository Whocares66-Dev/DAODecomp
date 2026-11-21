#include <typeinfo>

#pragma optimize("s", on)
// Constructs a non-RTTI exception by passing its message to bad_typeid.
// FUNCTION: 0x008E102D
std::__non_rtti_object::__non_rtti_object(const char* message)
    : bad_typeid(message)
{
}
#pragma optimize("", on)
