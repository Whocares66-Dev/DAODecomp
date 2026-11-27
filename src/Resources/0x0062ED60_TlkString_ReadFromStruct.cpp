#include "Gff4/Block.h"
#include <StdWString.h>
#include "LocString.h"


namespace TlkString {
LocString ReadFromStruct(Gff4::Block* reader, volatile unsigned int offset);
}
// FUNCTION: 0x0062ED60
LocString TlkString::ReadFromStruct(Gff4::Block* reader, volatile unsigned int offset)
{
    LocString result;
    int* data = (int* volatile&)reader->data;
    unsigned int& pos = const_cast<unsigned int&>(offset);
    unsigned int id = *(unsigned int*)((char*)data + pos);
    result.stringId = id;
    Gff4::Block* child = 0;
    if (reader->FindChild(pos + 4, (Gff4::Block **)((void**)&child))) {
        int* childData = (int *)(child->data);
        const wchar_t* text = (const wchar_t*)((char*)childData + 4);
        result.SetText(text);
    }
    return result;
}








