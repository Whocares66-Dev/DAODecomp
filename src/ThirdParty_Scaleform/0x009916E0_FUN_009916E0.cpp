struct Entry { unsigned short text[22]; unsigned char length; char pad[3]; };
struct Array { Entry* entries; };
struct Key { const unsigned short* text; int length; };
class FUN_00990A10_Class { public: int FUN_00990A10(const unsigned short*, int, const unsigned short*, volatile int); };
// Searches sorted entries for a matching key.
// FUNCTION: 0x009916E0
int FUN_009916E0(Array* array, int count, Key* key, FUN_00990A10_Class* comparator) {
    int low = 0;
    int high = count - 1;
    if (low < high) {
        do {
            if (high == -1) break;
            int mid = (low + high) / 2;
            Entry* entry = &array->entries[mid];
            int result = -comparator->FUN_00990A10(key->text, key->length, entry->text, entry->length);
            if (!result) return mid;
            if (result < 0) low = mid + 1;
            else high = mid - 1;
        } while (low < high);
    }
    if (low == high) {
        Entry* entry = &array->entries[low];
        int result = -comparator->FUN_00990A10(key->text, key->length, entry->text, entry->length);
        if (result == 0) return low;
    }
    return -1;
}


