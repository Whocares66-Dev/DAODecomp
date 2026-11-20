extern "C" int __cdecl memcmp(const void*, const void*, unsigned int);
#pragma function(memcmp)
struct FeslEntry { char* first; char* last; int unk08[6]; };
struct FeslKey { char* first; char* last; };
// Finds the lower bound of a byte-string key in a sorted range.
// FUNCTION: 0x004387F0
FeslEntry* FUN_004387F0(FeslEntry* first, FeslEntry* last, const FeslKey* key) {
    int count = last - first;
    if (count > 0) {
        char* b = key->first;
        int blen = key->last - b;
        do {
            int half = count >> 1;
            FeslEntry* middle = first + half;
            char* a = middle->first;
            int alen = middle->last - a;
            const int& n = blen < alen ? blen : alen;
            int cmp = memcmp(a, b, n);
            if (cmp == 0) {
                if (alen < blen) cmp = -1;
                else cmp = alen > blen;
            }
            if (cmp < 0) {
                first = middle + 1;
                count -= half + 1;
            } else count = half;
        } while (count > 0);
    }
    return first;
}


