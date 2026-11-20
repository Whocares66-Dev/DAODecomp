struct Comparator { int FUN_009AF220(int* item, float key); };
struct SearchArray { int** items; int count; };
// Binary searches a sorted pointer array by the supplied float key.
// FUNCTION: 0x009AF480
int FUN_009AF480(SearchArray* array, float* key, Comparator* comparator)
{
    int low = 0;
    int count = array->count;
    if (count > 0) {
        int** items = array->items;
        do {
            int half = count >> 1;
            int result = comparator->FUN_009AF220(items[half + low], *key);
            if (result < 0) {
                low = half + low + 1;
                count += -1 - half;
            } else {
                count = half;
            }
        } while (count > 0);
    }
    return low;
}

