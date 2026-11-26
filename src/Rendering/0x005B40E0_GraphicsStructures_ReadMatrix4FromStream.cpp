#include "WideStringStream.h"

namespace GraphicsStructures {
void __stdcall ReadMatrix4FromStream(WideStringStream* stream, float* out);
}

// FUNCTION: 0x005B40E0
void __stdcall GraphicsStructures::ReadMatrix4FromStream(WideStringStream* stream, float* out)
{
    float* p = out;
    int i = 0;
    do {
        if (stream->AtEnd()) {
            return;
        }
        stream->stream >> *p;
        ++i;
        ++p;
    } while (i < 0x10);
}
