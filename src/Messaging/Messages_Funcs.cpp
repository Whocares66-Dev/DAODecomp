#include "PCH/GUIPCH.h"
#include <istream>
#include "Endian.h"
#include "Math/Color4f.h"

namespace Messages
{
// FUNCTION: 0x004EDC90
std::wistream *StreamReadInt2(std::wistream *stream, int *value)
{
    *stream >> *value;
    *stream >> value[1];
    return stream;
}

// FUNCTION: 0x004EDCC0
std::wistream *StreamReadInt4(std::wistream *stream, int *values)
{
    *stream >> values[0];
    *stream >> values[1];
    *stream >> values[2];
    *stream >> values[3];
    return stream;
}
} // namespace Messages

// FUNCTION: 0x004EDD00
void Endian::SwapColorArray(void *p, int count)
{
    unsigned int remaining = count;
    if (remaining > 0)
    {
        Math::Color4f *colors = static_cast<Math::Color4f *>(p);
        do
        {
            SwapVector4(colors);
            ++colors;
        } while (--remaining != 0);
    }
}

namespace Messages
{
// FUNCTION: 0x004EDD30
std::wistream *StreamReadFloat4(std::wistream *stream, float *value)
{
    *stream >> value[0];
    *stream >> value[1];
    *stream >> value[2];
    *stream >> value[3];
    return stream;
}
} // namespace Messages
