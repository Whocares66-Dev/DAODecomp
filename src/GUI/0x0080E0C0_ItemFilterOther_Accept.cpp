// Candidate for 0x0080E0C0 ItemFilterOther::Accept.

class CItem {
public:
    unsigned int GetEquippableSlots();
};

class ItemFilter {
public:
    virtual ~ItemFilter();
    virtual bool Accept(void* item) = 0;
    bool IsCraftingItem(void* item);
};

class ItemFilterOther : public ItemFilter {
public:
    virtual bool Accept(void* item);
};

// FUNCTION: 0x0080E0C0
bool ItemFilterOther::Accept(void* item)
{
    unsigned int slots = ((CItem*)((char*)item + 0x440))->GetEquippableSlots();
    return (slots & 0xd9ef7) == 0 && !IsCraftingItem(item);
}
