// The original translation unit of the object 0x006A4500..0x006A4EA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define NOMINMAX
#include "CCPlaceable.h"
#include "ItemLocation.h"
#include "Gff4/Block.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Field.h"
#include "Gff4/File.h"
#include "Gff4/TemplateView.h"
#include "Messages/Private/MessageHandler.h"

static __forceinline unsigned int GetFieldOffset(const Gff4::Field *field)
{
    return field->offset;
}

// FUNCTION: 0x006A4500
bool CCPlaceable::IsInventoryEmpty()
{
    ItemLocation *loc = inventory.Get();
    return loc->ItemLocation::GetItemCount() == 0;
}

// FUNCTION: 0x006A4860
void Gff4::BlockRef::SetSint16(unsigned int fieldId, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = (Gff4::Field *)view.FindFieldById(fieldId);
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg)
            return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29)
            return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30)
            return;
        if ((t & 0xffff) != 3)
            return;
        block->WriteUInt16(GetFieldOffset(field) + blockOffset, (unsigned short *)value);
    }
}

namespace Messages
{
namespace Private
{
// FUNCTION: 0x006A4CF0
bool MessageHandler::Handle_GameObjectReceiver(void *receiver, void *message)
{
    char *p = receiver ? (char *)receiver - 0x18 : 0;
    return (((Target *)(p + adjust))->*handlerFn)(message);
}
} // namespace Private
} // namespace Messages

// FUNCTION: 0x006A4D50
unsigned short Gff4::Block::ReadUInt16(void *file, int offset)
{
    Gff4::Block *block = (Gff4::Block *)file;
    return *(unsigned short *)((unsigned char *)block->data + offset);
}
