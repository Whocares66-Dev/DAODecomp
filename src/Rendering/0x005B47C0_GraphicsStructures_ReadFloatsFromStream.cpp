#include <istream>

namespace GraphicsStructures {
void __stdcall ReadFloatsFromStream(std::wistream* stream, int count, float* out);
}

// FUNCTION: 0x005B47C0
void __stdcall GraphicsStructures::ReadFloatsFromStream(std::wistream* stream, int count, float* out)
{
    int n = count;
    if (n > 0) {
        float* p = out;
        do {
            *stream >> *p;
            p += 1;
        } while (--n != 0);
    }
}
