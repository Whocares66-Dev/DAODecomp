// Candidate for 0x006A4440 CCItem::IsDroppableByte. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCItem {
public:
    int pad0[0x4B0 / 4];
    unsigned char droppable;
    static unsigned char IsDroppableByte(CCItem* item);
};

// FUNCTION: 0x006A4440
unsigned char CCItem::IsDroppableByte(CCItem* item)
{
    return item->droppable;
}
