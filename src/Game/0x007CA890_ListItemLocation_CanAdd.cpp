extern unsigned int g_inventoryFlags;

class CCItem {
public:
    bool IsStackable();
    bool CanStack(void* other);
};

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class ItemLocation {
public:
    virtual ~ItemLocation();
    int ownerId;
    int pad8;
    int first;   // +0x0C
    int last;    // +0x10
    void* GetItemAt(void* location);
};

class ListItemLocation : public ItemLocation {
public:
    int pad14[(0x28 - 0x14) / 4];
    SmartData::Attribute maxItems;   // +0x28
    bool CanAdd(void* item, void* location);
};

// FUNCTION: 0x007CA890
bool ListItemLocation::CanAdd(void* item, void* location)
{
    if (g_inventoryFlags & 0x10)
        return true;
    int count;
    if (first == 0)
        count = 0;
    else
        count = (last - first) >> 2;
    SmartData::Attribute* attr = &maxItems;
    bool full;
    if (count >= attr->Get() && attr->Get() != -1)
        full = true;
    else
        full = false;
    if (((CCItem*)item)->IsStackable()) {
        void* other = this->GetItemAt(location);
        if (other != 0) {
            if (((CCItem*)item)->CanStack(other))
                return true;
        }
    }
    return !full;
}
