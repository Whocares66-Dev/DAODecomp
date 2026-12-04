#include "ItemMove.h"
#include "CCItem.h"

// From src/Game/0x006B2320_ItemMove_operator.cpp
// FUNCTION: 0x006B2320
ItemMove &ItemMove::operator=(const ItemMove &other)
{
    const ItemMove *s = &other;
    success = s->success;
    key.index = s->key.index;
    key.group = s->key.group;
    key.slot = s->key.slot;
    key.set = s->key.set;
    key.reserved10 = s->key.reserved10;
    key.reserved14 = s->key.reserved14;
    item = s->item;
    displaced = s->displaced;
    itemChanged = s->itemChanged;
    count = s->count;
    message.resolved = s->message.resolved;
    message.stringId = s->message.stringId;
    message.text.operator=(s->message.text);
    message.tlkFlag = s->message.tlkFlag;
    message.hasText = s->message.hasText;
    message.isLiteral = s->message.isLiteral;
    return *this;
}

// From src/Game/0x006B23B0_ItemMove_ItemMove_constItemMove.cpp
// FUNCTION: 0x006B23B0
ItemMove::ItemMove(const ItemMove &other)
    : success(other.success), key(other.key), item(other.item), displaced(other.displaced),
      itemChanged(other.itemChanged), count(other.count), message(other.message)
{
}
