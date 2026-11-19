class CItem {
public:
    unsigned int GetEquippableSlots();
};

class ItemFilter {
public:
    virtual ~ItemFilter();
    virtual int Accept(void* item) = 0;
};

class ItemFilterArmour : public ItemFilter {
public:
    virtual int Accept(void* item);
};

// FUNCTION: 0x0080E030
int ItemFilterArmour::Accept(void* item)
{
    CItem* p = (CItem*)((char*)item + 0x440);
    if ((p->GetEquippableSlots() & 0xc80f0) == 0) {
        if (p->GetEquippableSlots() != 2)
            return 0;
    }
    return 1;
}
