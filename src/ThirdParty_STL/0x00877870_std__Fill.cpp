#include <algorithm>
#include "D3DDriver/D3DUmbraRenderer.h"
#include "Math/VectorUA4f.h"

// FUNCTION: 0x00877870 std::_Fill<D3DDriver::DebugLine*,D3DDriver::DebugLine>
template<> void std::_Fill<D3DDriver::DebugLine*, D3DDriver::DebugLine>(
    D3DDriver::DebugLine* first, D3DDriver::DebugLine* last,
    const D3DDriver::DebugLine& value)
{
    if (first != last) {
        const void* sourceTo = &value.to;
        unsigned int* color = &first->c0;
        do {
            ((Math::VectorUA4f*)&first->from)->Math::VectorUA4f::VectorUA4f((const void*)&value.from);
            ((Math::VectorUA4f*)(color - 4))->Math::VectorUA4f::VectorUA4f(sourceTo);
            color[0] = value.c0;
            color[1] = value.c1;
            color[2] = value.c2;
            color[3] = value.c3;
            ++first;
            color += sizeof(D3DDriver::DebugLine) / sizeof(unsigned int);
        } while (first != last);
    }
}

