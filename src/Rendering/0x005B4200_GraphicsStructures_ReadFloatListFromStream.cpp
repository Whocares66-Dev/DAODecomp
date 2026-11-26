#include <vector>
#include "WideStringStream.h"

namespace GraphicsStructures {
void __stdcall ReadFloatListFromStream(WideStringStream* stream, std::vector<float>* v);
}

// FUNCTION: 0x005B4200
void __stdcall GraphicsStructures::ReadFloatListFromStream(WideStringStream* stream, std::vector<float>* v)
{
    float value;
    while (!stream->AtEnd()) {
        stream->stream >> value;
        v->push_back(value);
    }
}
