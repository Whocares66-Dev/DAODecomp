#include "../../include/std/__non_rtti_object.h"

#pragma optimize("s", on)
// Constructs a non-RTTI exception by passing its message to bad_typeid.
// FUNCTION: 0x008E102D
std::__non_rtti_object::__non_rtti_object(const char* message)
    : bad_typeid(message)
{
}
#pragma optimize("", on)

#pragma optimize("s", on)
// Copies a non-RTTI exception by copying its bad_typeid base.
// FUNCTION: 0x008E1045
std::__non_rtti_object::__non_rtti_object(const __non_rtti_object& source)
    : bad_typeid(source)
{
}
#pragma optimize("", on)
