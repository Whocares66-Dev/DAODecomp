#include "WideStringStream.h"

namespace GraphicsStructures {
void __stdcall ReadVector4FromStream(WideStringStream* stream, float* out);
}

// FUNCTION: 0x005B40A0
void __stdcall GraphicsStructures::ReadVector4FromStream(WideStringStream* stream, float* out)
{
    float* p = out;
    int i = 0;
    do {
        if (stream->AtEnd()) {
            return;
        }
        stream->stream >> *p;
        i = i + 1;
        p = p + 1;
    } while (i < 4);
}
