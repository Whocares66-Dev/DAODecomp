// The original translation unit of the object 0x00773BD0..0x00773C10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "BuyItemMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x00773BD0
void BuyItemMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&itemId);
    input->ReadInt32(&count);
}
