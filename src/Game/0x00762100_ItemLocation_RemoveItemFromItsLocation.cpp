#define STDWSTRING_GS_BUFFER
#define LOCSTRING_DTOR
// Supply the nonvirtual removal declarations omitted by the shared interface.
// No data members or virtual functions are added to the shared class.
#define MoveItemFindingPlace(...) MoveItemFindingPlace(__VA_ARGS__); bool CanRemoveChecked(void*); static ItemMove RemoveItemFromItsLocation(CCItem*, int)
#include <ItemMove.h>
#undef MoveItemFindingPlace

// The shared header does not yet describe the location's virtual interface.
struct ItemLocationRemovalInterface {
    virtual ~ItemLocationRemovalInterface();
    virtual void Add(void*, void*);
    virtual ItemMove Remove(CCItem*, int);
};

// FUNCTION: 0x00762100
ItemMove ItemLocation::RemoveItemFromItsLocation(CCItem* item, int count)
{
    ItemMove result;
    result.item = item;
    if (item != 0) {
        ItemLocation* loc = *reinterpret_cast<ItemLocation**>(reinterpret_cast<char*>(item) + 0x4e8);
        if (loc != 0) {
            if (loc->CanRemoveChecked(item)) {
                result.operator=(&reinterpret_cast<ItemLocationRemovalInterface*>(loc)->Remove(item, count));
            }
        } else {
            result.success = 1;
            result.item = item;
        }
    }
    return result;
}
