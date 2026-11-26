#include "WideStringStream.h"
#include <istream>

namespace GraphicsStructures {
void __stdcall ReadVector3FromStream(WideStringStream* stream, float* out);
}

namespace GraphicsStructures {
void __stdcall ReadVector4FromStream(WideStringStream* stream, float* out);
}

namespace GraphicsStructures {
void __stdcall ReadMatrix4FromStream(WideStringStream* stream, float* out);
}

namespace GraphicsStructures {

// From src/Rendering/0x005B4060_GraphicsStructures_ReadVector3FromStream.cpp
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

// From src/Rendering/0x005B40A0_GraphicsStructures_ReadVector4FromStream.cpp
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

// From src/Rendering/0x005B40E0_GraphicsStructures_ReadMatrix4FromStream.cpp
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

// From src/Rendering/0x005B4120_GraphicsStructures_ReadIntAndVector3FromStream.cpp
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
