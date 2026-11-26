#include <vector>
#include "WideStringStream.h"

namespace GraphicsStructures {
void __stdcall ReadIntListFromStream(WideStringStream* stream, std::vector<unsigned int>* v);
}

namespace GraphicsStructures {
void __stdcall ReadFloatListFromStream(WideStringStream* stream, std::vector<float>* v);
}

namespace GraphicsStructures {

// From src/Rendering/0x005B4160_GraphicsStructures_ReadIntListFromStream.cpp
// FUNCTION: 0x005B4160
void __stdcall GraphicsStructures::ReadIntListFromStream(WideStringStream* stream, std::vector<unsigned int>* v)
{
    unsigned int value;
    while (!stream->AtEnd()) {
        stream->stream >> value;
        v->push_back(value);
    }
}

// From src/Rendering/0x005B4200_GraphicsStructures_ReadFloatListFromStream.cpp
// FUNCTION: 0x005B4200
void __stdcall GraphicsStructures::ReadFloatListFromStream(WideStringStream* stream, std::vector<float>* v)
{
    float value;
    while (!stream->AtEnd()) {
        stream->stream >> value;
        v->push_back(value);
    }
}

// From src/Rendering/0x005B42A0_GraphicsStructures_ReadUShortListFromStream.cpp
// FUNCTION: 0x005B42A0
void __stdcall ReadUShortListFromStream(WideStringStream* stream, std::vector<unsigned short>* v)
{
    unsigned short value;
    while (!stream->AtEnd()) {
        stream->stream >> value;
        v->push_back(value);
    }
}

}
