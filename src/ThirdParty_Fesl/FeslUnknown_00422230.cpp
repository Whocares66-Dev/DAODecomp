#include "Fesl/FeslUnknown_00422230.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "DirtySDK/TagField.h"

// FUNCTION: 0x00422230
Fesl::FeslUnknown_00422230::FeslUnknown_00422230(FeslUnknown_0041F960 *fields)
{
    owner = fields;
    index = 0;
    const char *tag = reinterpret_cast<const char *>(fields->FUN_0041FC40("nextChunkFlag"));
    int value = tag ? DirtySDK::TagFieldGetNumber(tag, 0) : 0;
    nextChunk = value != 0;
}
