namespace std {
template<class T> struct vector {
    void* storage[4];
    vector() {}
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    void push_back(T const& value);
};
}

#define STDWSTRING_GS_BUFFER
#define LOCSTRING_DTOR
#include <LocString.h>

struct ItemLocationKey {
    int f[6];
};

class CCItem;

class ItemMove {
public:
    unsigned char success;
    ItemLocationKey key;
    CCItem* item;
    std::vector<CCItem*> displaced;
    unsigned char itemChanged;
    int count;
    LocString message;
    ItemMove();
    ~ItemMove();
    ItemMove& operator=(const ItemMove& other);
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual ItemMove Add(CCItem* item, void* location);
    bool CanAddChecked(void* item, void* location);
    unsigned int ownerId;
    static ItemMove __cdecl TryAddItem(CCItem* item, ItemLocation* dest, void* location);
};

// FUNCTION: 0x00762010
ItemMove __cdecl ItemLocation::TryAddItem(CCItem* item, ItemLocation* dest, void* location)
{
    ItemMove result;
    result.item = item;
    if (item != 0 && dest != 0 && dest->CanAddChecked(item, location)) {
        result = dest->Add(item, location);
        if (!result.success)
            result.displaced.push_back(result.item);
    }
    return result;
}
