struct Element { int a, b, c; };
struct Array { int count; int unk4, unk8; Element** blocks; };
typedef bool (__cdecl *Compare)(Element*, Element*);
__forceinline Element& Get(Array* x, unsigned i) { return x->blocks[i >> 6][i & 63]; }
// Sorts segmented 12-byte elements using the supplied comparison.
// FUNCTION: 0x009E4D20
void FUN_009E4D20(Array* array, Compare compare)
{
    unsigned left = 0;
    int i = 1;
    int count = array->count;
    for (; i < count; ++i) {
        while (compare(&Get(array,left+1), &Get(array,left))) {
            Element* a = &Get(array,left);
            Element* b = &Get(array,left+1);
            Element temp = *b;
            *b = *a;
            *a = temp;
            if ((int)left <= 0) break;
            --left;
        }
        left = i;
    }
}
