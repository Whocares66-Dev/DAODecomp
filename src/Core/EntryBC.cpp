#include "NameRegistry/EntryBC.h"

// From src/Core/0x00A323E0_NameRegistry_EntryBC_EntryBC.cpp
// FUNCTION: 0x00A323E0
NameRegistry::EntryBC::~EntryBC()
{
    if (p8c)
        delete p8c;
    if (p90)
        delete[] p90;
    if (p94)
        delete p94;
    if (p98)
        delete p98;
    if (p9c)
        delete p9c;
    if (pa0)
        delete[] pa0;
    if (pa4)
        delete pa4;
    if (pa8)
        delete pa8;
}
