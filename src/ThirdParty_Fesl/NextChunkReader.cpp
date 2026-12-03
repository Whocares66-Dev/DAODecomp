// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/NextChunkReader.h"
#include "Fesl/TxnPacket.h"
#include "DirtySDK/TagField.h"

// FUNCTION: 0x00422230
Fesl::NextChunkReader::NextChunkReader(TxnPacket *fields)
{
    owner = fields;
    index = 0;
    const char *tag = reinterpret_cast<const char *>(fields->FUN_0041FC40("nextChunkFlag"));
    int value = tag ? DirtySDK::TagFieldGetNumber(tag, 0) : 0;
    nextChunk = value != 0;
}
