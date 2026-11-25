#include <istream>

namespace Messages {
// FUNCTION: 0x004EDC90
void* StreamReadInt2(std::wistream* stream, int* value)
{
    *stream >> *value;
    *stream >> value[1];
    return stream;
}
}
