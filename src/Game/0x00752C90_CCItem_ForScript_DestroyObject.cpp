// Candidate for 0x00752C90 CCItem::ForScript_DestroyObject.

class ItemMove {
public:
    int pad0[0x58 / 4];
    ~ItemMove();
};

class ItemLocation {
public:
    static void* RemoveItemFromItsLocation(void* out, void* item, int count);
};

class CCObject {
public:
    void ForScript_DestroyObject(int param);
};

class CCItem : public CCObject {
public:
    void ForScript_DestroyObject(int param);
};

// FUNCTION: 0x00752C90
void CCItem::ForScript_DestroyObject(int param_1)
{
    int raw[0x60 / 4];
    if (param_1 == 0) {
        ItemLocation::RemoveItemFromItsLocation(raw, this, -1);
        ((ItemMove*)raw)->~ItemMove();
    }
    CCObject::ForScript_DestroyObject(param_1);
}
