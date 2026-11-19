// Candidate for 0x0080E010 ItemFilterWeapons::Accept.

class CItem {
public:
    unsigned int GetEquippableSlots();
};

class ItemFilter {
public:
    virtual ~ItemFilter();
    virtual bool Accept(void* item) = 0;
};

class ItemFilterWeapons : public ItemFilter {
public:
    virtual bool Accept(void* item);
};

// FUNCTION: 0x0080E010
bool ItemFilterWeapons::Accept(void* item)
{
    unsigned int slots = ((CItem*)((char*)item + 0x440))->GetEquippableSlots();
    return (slots & 0x10005) != 0;
}
