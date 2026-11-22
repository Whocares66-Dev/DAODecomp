// Candidate for 0x00752C90 CCItem::ForScript_DestroyObject.
#include "ItemMove.h"

// Operations not yet exposed by ItemMove.h.
namespace Detail {
class ItemLocation : public ::ItemLocation {
public:
    static void* RemoveItemFromItsLocation(void* out, void* item, int count);
};
}

class CCObject {
public:
    void ForScript_DestroyObject(int param);
};

// FUNCTION: 0x00752C90
void CCItem::ForScript_DestroyObject(int param_1)
{
    int raw[0x60 / 4];
    if (param_1 == 0) {
        Detail::ItemLocation::RemoveItemFromItsLocation(raw, this, -1);
        ((ItemMove*)raw)->~ItemMove();
    }
    ((CCObject*)this)->CCObject::ForScript_DestroyObject(param_1);
}
