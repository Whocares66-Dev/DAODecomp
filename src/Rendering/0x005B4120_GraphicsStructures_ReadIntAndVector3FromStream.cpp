#include <istream>

namespace GraphicsStructures {

// FUNCTION: 0x005B4120
void __stdcall ReadIntAndVector3FromStream(std::wistream* stream, void* out)
{
    float* f = (float*)out;
    *stream >> *(unsigned int*)out;
    *stream >> f[1];
    *stream >> f[2];
    *stream >> f[3];
}

}
