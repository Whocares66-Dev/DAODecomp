// Candidate for 0x00758330 CCItem::Clone. Check: python tools/daocheck.py <this file>

class CCItem {
public:
    virtual ~CCItem();
    virtual void* Clone();
    void* CloneObject();
};

// FUNCTION: 0x00758330
void* CCItem::Clone()
{
    void* p = CloneObject();
    if (p != 0)
        return (char*)p + 0x18;
    return 0;
}
