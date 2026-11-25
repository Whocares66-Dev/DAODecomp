#include <vector>
#include "WideStringStream.h"

namespace GraphicsStructures {
void __stdcall ReadIntListFromStream(WideStringStream* stream, std::vector<unsigned int>* v);
}

// FUNCTION: 0x005B4160
void __stdcall GraphicsStructures::ReadIntListFromStream(WideStringStream* stream, std::vector<unsigned int>* v)
{
    unsigned int value;
    while (!stream->AtEnd()) {
        stream->stream >> value;
        v->push_back(value);
    }
}
