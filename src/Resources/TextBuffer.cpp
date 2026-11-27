#include "XMLParser3000/XMLNodeBuilder.h"
#include "ECMemory/ECMemory.h"

// FUNCTION: 0x008527F0
void XMLParser3000::TextBuffer::Release()
{
    unk0 = 0;
    unk4 = 0;
    ECMemory::Free(unk8);
    unk8 = 0;
}
