// Candidate for 0x007582C0 CCItem::CloneObject. Check: python tools/daocheck.py <this file>

class CCBase {
public:
    virtual ~CCBase();
    char pad0[0x14];
};

class CItem {
public:
    virtual ~CItem();
    void* CloneObject();
    char pad1[0x68 - 4];
};

class CCItem : public CCBase, public CItem {
public:
    CCItem(const CCItem& other);
    char pad2[0x700 - 0x18 - 0x68];
};

// FUNCTION: 0x007582C0
void* CItem::CloneObject()
{
    return new CCItem(*(CCItem*)((char*)this - 0x18));
}
