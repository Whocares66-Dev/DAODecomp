#pragma function(memcmp)
int __cdecl memcmp(void* a, void* b, unsigned int n);
struct Range { unsigned char* first; unsigned char* last; };
// FUNCTION: 0x00438210
bool FUN_00438210(const Range* a, const Range* b) {
    unsigned char* bp = b->first;
    unsigned char* ap = a->first;
    int lenA = (int)(a->last - ap);
    int lenB = (int)(b->last - bp);
    int* len = &lenB;
    if (lenB >= lenA) len = &lenA;
    unsigned int result = (unsigned int)memcmp(ap, bp, *len);
    if (result == 0) {
        if (lenA < lenB) result = 0xffffffffu;
        else result = (unsigned int)(lenA > lenB);
    }
    return (int)result < 0;
}

