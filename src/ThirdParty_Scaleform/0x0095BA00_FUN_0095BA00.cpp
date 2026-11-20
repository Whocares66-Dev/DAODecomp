struct Item { virtual void Destroy(int); };
struct Array { Item** items; unsigned count; };
// Destroys each item and clears the array.
// FUNCTION: 0x0095BA00
void __fastcall FUN_0095BA00(Array* array)
{
    unsigned i = 0;
    if (i < array->count) {
        do {
            array->items[i]->Destroy(0);
            ++i;
        } while (i < array->count);
    }
    array->items = 0;
    array->count = 0;
}

