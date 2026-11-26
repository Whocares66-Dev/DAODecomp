#ifndef INC_GFXPATHDATASTORAGE_H
#define INC_GFXPATHDATASTORAGE_H

#include "gfx/GTypes.h"
#include "gfx/GContainers.h"

template<class ContainerType>
class GFxPathDataDecoder
{
public:
    const ContainerType* Data;

    UInt ReadUInt30(UInt pos, UInt* v) const;
};

#endif
