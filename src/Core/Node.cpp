#include "Resources.h"
#include "../../include/NameRegistry/Node.h"

namespace ECMemory {
}

// FUNCTION: 0x00A32510
NameRegistry::Node::~Node()
{
    Resources* r = res;
    if (r != 0)
    {
        r->Release();
        ::operator delete(r);
    }
}
