#include <istream>

namespace Messages {
// FUNCTION: 0x004EDCC0
void* StreamReadInt4(std::wistream* stream, int* values)
{
    *stream >> values[0];
    *stream >> values[1];
    *stream >> values[2];
    *stream >> values[3];
    return stream;
}
}
