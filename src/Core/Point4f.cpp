#include "Math/Point4f.h"

// Array construction emits the out-of-line default constructor used by the
// executable.
// FUNCTION: 0x00462180 Math::Point4f::Point4f
Math::Point4f *NewPoint4fArray(unsigned int count)
{
    return new Math::Point4f[count];
}
