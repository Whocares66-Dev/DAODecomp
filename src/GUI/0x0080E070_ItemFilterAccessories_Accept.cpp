// Candidate for 0x0080E070 ItemFilterAccessories::Accept.

class CItem {
public:
    unsigned int GetEquippableSlots();
};

class ItemFilter {
public:
    virtual ~ItemFilter();
    virtual bool Accept(void* item) = 0;
};

class ItemFilterAccessories : public ItemFilter {
public:
    virtual bool Accept(void* item);
};

// FUNCTION: 0x0080E070
bool ItemFilterAccessories::Accept(void* item)
{
    unsigned int slots = ((CItem*)((char*)item + 0x440))->GetEquippableSlots();
    return (slots & 0x1e00) != 0;
}
