#include "WideStringStream.h"

namespace GraphicsStructures {
void __stdcall ReadVector3FromStream(WideStringStream* stream, float* out);
}

// FUNCTION: 0x005B4060
void __stdcall GraphicsStructures::ReadVector3FromStream(WideStringStream* stream, float* out)
{
    int i = 0;
    float* v = out;
    do {
        if (stream->AtEnd())
            break;
        stream->stream >> *v;
        i = i + 1;
        v = v + 1;
    } while (i < 3);
    out[3] = 0.0f;
}
