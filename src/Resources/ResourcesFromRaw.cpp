#include "PCH/ResourcesPCH.h"
#include "Resources.h"

// Folded default constructor (0x00451780): initializes resource to null.
Resources::Resources()
{
    resource = 0;
}

// Folded with every other "store the argument at [this]" constructor
// (0x008C9290); its own unit so callers keep a real call to it.
Resources::Resources(Resource *raw)
{
    resource = raw;
}
