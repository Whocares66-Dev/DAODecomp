struct Entry { unsigned short text[22]; unsigned char length; char pad[3]; };
struct Array { Entry* data; };
struct Key { const unsigned short* text; int length; };
class FUN_00990A10_Class { public: int FUN_00990A10(const unsigned short*, int, const unsigned short*, volatile int); };
// Searches sorted entries for a key and returns its position.
// FUNCTION: 0x00991630
int FUN_00991630(Array* array, int count, Key* key, FUN_00990A10_Class* compare)
{
    int lo = 0;
    int hi = count - 1;
    if (hi > 0) {
        do {
            if (hi == -1) break;
            int mid = (hi + lo) / 2;
            Entry* entry = &array->data[mid];
            int result = -compare->FUN_00990A10(key->text, key->length, entry->text, entry->length);
            if (result == 0) return mid;
            if (result < 0) lo = mid + 1;
            else hi = mid - 1;
        } while (lo < hi);
    }
    if (lo <= hi) {
        int length = key->length;
        const unsigned short* text = key->text;
        Entry* entry = &array->data[lo];
        do {
            if (-compare->FUN_00990A10(text, length, entry->text, entry->length) >= 0) return lo;
            ++lo;
            ++entry;
        } while (lo <= hi);
    }
    return lo;
}
