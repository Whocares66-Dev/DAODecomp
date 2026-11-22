#define STDWSTRING_GS_BUFFER
#define LOCSTRING_DTOR

// Complete the ItemLocation interface in this TU until these declarations
// can be moved to the shared header. Keep its existing static operation.
#define MoveItemFindingPlace(itemArg, destArg) MoveItemFindingPlace(itemArg, destArg); \
    virtual ~ItemLocation(); \
    virtual ItemMove Add(CCItem* item, void* location); \
    bool CanAddChecked(void* item, void* location); \
    unsigned int ownerId; \
    static ItemMove __cdecl TryAddItem(CCItem* item, ItemLocation* dest, void* location)
#include <ItemMove.h>
#undef MoveItemFindingPlace

struct ItemVectorOps : std::vector<CCItem*> {
    void push_back(CCItem* const& value);
};

// FUNCTION: 0x00762010
ItemMove __cdecl ItemLocation::TryAddItem(CCItem* item, ItemLocation* dest, void* location)
{
    ItemMove result;
    result.item = item;
    if (item != 0 && dest != 0 && dest->CanAddChecked(item, location)) {
        result.operator=(&dest->Add(item, location));
        if (!result.success)
            static_cast<ItemVectorOps&>(result.displaced).push_back(result.item);
    }
    return result;
}
