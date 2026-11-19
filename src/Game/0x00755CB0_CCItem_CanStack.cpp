// Candidate for 0x00755CB0 CCItem::CanStack.

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CCItem {
public:
    int pad0[0x5F0 / 4];
    SmartData::Attribute stackSize;
    bool IsStackable();
    int GetMaxStackSize();
    bool CanMergeWith(CCItem* other);
    int CanStack(void* other);
};

// FUNCTION: 0x00755CB0
int CCItem::CanStack(void* other)
{
    CCItem* o = (CCItem*)other;
    if (o->IsStackable()) {
        if (IsStackable()) {
            int a = o->stackSize.Get();
            int b = o->GetMaxStackSize();
            if (a < b) {
                if (CanMergeWith(o)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
