#include <vector>
#include "WideStringStream.h"

namespace GraphicsStructures {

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
