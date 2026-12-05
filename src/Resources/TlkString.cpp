#include "PCH/ResourcesPCH.h"
#include "Gff4/Block.h"
#include "LocString.h"

namespace TlkString
{

// FUNCTION: 0x0062ED60
LocString ReadFromStruct(Gff4::Block *reader, unsigned int offset)
{
    LocString result;
    const char *data = static_cast<const char *>(static_cast<void *volatile &>(reader->data));
    const unsigned int pos = offset;
    unsigned int id = *reinterpret_cast<const unsigned int *>(data + pos);
    result.stringId = id;
    const Gff4::Block *constReader = reader;
    const Gff4::Block *child = 0;
    if (constReader->FindChild(pos + 4, &child))
    {
        const char *childData = static_cast<const char *>(child->data);
        const wchar_t *text = reinterpret_cast<const wchar_t *>(childData + sizeof(id));
        result.SetText(text);
    }
    return result;
}
} // namespace TlkString
