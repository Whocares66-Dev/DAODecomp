#include <istream>

namespace GraphicsStructures {
void __stdcall ReadFloatFromStream(std::wistream* stream, float* out);
}

// FUNCTION: 0x005B4340
void __stdcall GraphicsStructures::ReadFloatFromStream(std::wistream* stream, float* out)
{
    *stream >> *out;
}
