#include <typeinfo>

#pragma optimize("s", on)
// Copies a non-RTTI exception by copying its bad_typeid base.
// FUNCTION: 0x008E1045
std::__non_rtti_object::__non_rtti_object(const __non_rtti_object& source)
    : bad_typeid(source)
{
}
#pragma optimize("", on)
