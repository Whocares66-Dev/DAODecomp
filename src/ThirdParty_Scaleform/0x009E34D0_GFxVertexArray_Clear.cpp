#include "GFxVertex.h"

// Empties the array and gives its storage back.
// FUNCTION: 0x009E34D0
void GFxVertexArray::Clear()
{
    Resize(0);
    Reserve(0, true);
}
