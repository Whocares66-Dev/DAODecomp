#include "../../include/ItemMove.h"
#include "../../include/CCItem.h"

// From src/Game/0x006B2320_ItemMove_operator.cpp
// FUNCTION: 0x006B2320
ItemMove& ItemMove::operator=(const ItemMove& other) {
    const ItemMove* s = &other;
    success = s->success;
    key.index = s->key.index;
    key.group = s->key.group;
    key.slot = s->key.slot;
    key.set = s->key.set;
    key.field10 = s->key.field10;
    key.field14 = s->key.field14;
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
ItemMove::ItemMove(const ItemMove& other)
    : success(other.success), key(other.key), item(other.item), displaced(other.displaced),
      itemChanged(other.itemChanged), count(other.count), message(other.message) {
}

// From src/Game/0x007616C0_ItemMove_ItemMove.cpp
// FUNCTION: 0x007616C0
ItemMove::~ItemMove() {}

// From src/Game/0x007617F0_ItemMove_ItemMove.cpp
// FUNCTION: 0x007617F0
ItemMove::ItemMove() : success(0), item(0), displaced(0), itemChanged(0), count(0) {}

// From src/Game/0x007621E0_ItemMove_DestroyDisplacedItems.cpp
// FUNCTION: 0x007621E0
void ItemMove::DestroyDisplacedItems() {
    for (unsigned int i = 0; i < displaced.size(); ++i) {
        displaced[i]->ForScript_DestroyObject(0);
    }
    displaced.Clear(false);
}

// From src/Game/0x00762FB0_ItemMove_MoveItemsTo.cpp
// FUNCTION: 0x00762FB0
void ItemMove::MoveItemsTo(ItemLocation* holder) {
    for (unsigned int i = 0; i < displaced.size(); ++i) {
        ItemLocation::MoveItemFindingPlace(displaced[i], holder);
    }
    displaced.Clear(false);
}

