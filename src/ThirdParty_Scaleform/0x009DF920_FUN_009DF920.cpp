struct Range { unsigned short start, kind, count, group; };
struct Item;
struct Parent { unsigned short unk0, unk2, unk4, unk6; int unk8[3]; Item* unk14; };
struct Node { int unk0, unk4, unk8; Item* unkC; Node* unk10; Node* unk14; Range rect; };
struct Item {
    Item *unk0, *unk4;
    Node* unk8;
    Item *unkC, *unk10, *unk14, *unk18;
    Parent* unk1C;
    unsigned short unk20, unk22, unk24, unk26;
};
struct Owner {
    char pad0[0x28];
    Item *unk28;
    char pad2C[8];
    int unk34;
    Item unk38;
    char pad60[0xc];
    Node *unk6C;
    void FUN_009DF780(Item*);
    Item* FUN_009DF920(Item*);
};
// Removes an item and combines it with its adjacent item when possible.
// FUNCTION: 0x009DF920
Item* Owner::FUN_009DF920(Item* item) {
    Owner* savedOwner = this;
    Parent* info = item->unk1C;
    Item* other = item->unk10;
    bool right = true;
    if (other == (Item*)((char*)info + 8)) {
        other = item->unkC;
        right = false;
        
    }
    if (other != (Item*)((char*)info + 8)) {
    Node* node = other->unk8;
    Node* spare = item->unk8;
    FUN_009DF780(item);
    unsigned a = item->unk22;
    unsigned b = item->unk24;
    item->unk0->unk4 = item->unk4;
    item->unk4->unk0 = item->unk0;
    Owner* owner = savedOwner;
    --owner->unk34;
    if (!(item->unk20 & 0x4000)) {
        item->unk14->unk18 = item->unk18;
        item->unk18->unk14 = item->unk14;
    }
    item->unkC->unk10 = item->unk10;
    item->unk10->unkC = item->unkC;
    item->unk4 = owner->unk28;
    owner->unk28 = item;
    if (!node->unk0 && !node->unk14 && node->rect.group == info->unk4) {
        bool adjacent;
        if (right) adjacent = b + a == node->rect.start;
        else adjacent = (unsigned)node->rect.count + node->rect.start == a;
        if (adjacent) {
        spare->unk10 = owner->unk6C;
        owner->unk6C = spare;
        if (right) node->rect.start = (unsigned short)a;
        node->rect.count += (unsigned short)b;
        goto combined;
        }
    }
    {
        spare->unk10 = node;
        spare->unk14 = 0;
        spare->unkC = other;
        Range range = {(unsigned short)a, info->unk2, (unsigned short)b, info->unk4};
        spare->rect = range;
        other->unk8 = spare;
    }
combined:
    if (right) other->unk22 = (unsigned short)a;
    other->unk24 += (unsigned short)b;
    if (other->unk20 & 0x4000) {
        other->unk20 &= 0xbfff;
        other->unk26 = 0;
        Item* anchor = &owner->unk38;
        other->unk18 = anchor->unk18;
        other->unk14 = anchor;
        anchor->unk18->unk14 = other;
        anchor->unk18 = other;
    }
    return other;
    }
    return 0;
}

