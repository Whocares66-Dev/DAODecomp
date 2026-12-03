// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR-

#include "Fesl/TxnPacket.h"

namespace Fesl
{

// FUNCTION: 0x00424420
TxnPacket::TxnPacket()
{
    data = 0;
    length = 0;
    capacity = 0;
    unk24 = 0;
    status = 0;
    unk1C = 0;
    messageType = 0;
    unk28 = 4;
    unk2C = false;
    last = 0;
    first = 0;
    chunkCount = 0;
    ownsChunks = false;
}

// FUNCTION: 0x00424460
TxnPacket::TxnPacket(unsigned char *buffer, int size)
{
    data = reinterpret_cast<char *>(buffer);
    capacity = size;
    length = 0;
    unk24 = 0;
    status = 0;
    unk1C = 0;
    messageType = 0;
    if (buffer)
        *buffer = 0;
    unk28 = 4;
    unk2C = false;
    last = 0;
    first = 0;
    chunkCount = 1;
    ownsChunks = false;
}

} // namespace Fesl
