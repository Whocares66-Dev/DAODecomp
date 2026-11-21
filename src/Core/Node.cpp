#include "../../include/NameRegistry/Node.h"

namespace ECMemory {
void operator_delete(void* p);
}

// FUNCTION: 0x00A32510
NameRegistry::Node::~Node()
{
    Resources* r = res;
    if (r != 0)
    {
        r->Release();
        ECMemory::operator_delete(r);
    }
}
