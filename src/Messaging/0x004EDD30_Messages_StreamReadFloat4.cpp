#include <istream>

namespace Messages {
// FUNCTION: 0x004EDD30
void* StreamReadFloat4(std::wistream* stream, float* value)
{
    *stream >> value[0];
    *stream >> value[1];
    *stream >> value[2];
    *stream >> value[3];
    return stream;
}
}
