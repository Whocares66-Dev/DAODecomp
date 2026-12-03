// The original translation unit of the object 0x007749C0..0x007749E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "AcquireItemMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x007749C0
void AcquireItemMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&itemId);
}
