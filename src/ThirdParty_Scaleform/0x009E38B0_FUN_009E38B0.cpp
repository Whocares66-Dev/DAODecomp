struct Array { int count; int unk4; void** data; };
__forceinline void** element(Array* a, int i) { return &a->data[i]; }
// Finds the insertion position using the supplied comparison.
// FUNCTION: 0x009E38B0
int FUN_009E38B0(Array* array, void** key, bool (__cdecl *compare)(void*, void*)) {
    int first = 0;
    int count = array->count;
    while (count > 0) {
        int half = count >> 1;
        int middle = first + half;
        if (compare(*key, *element(array, middle)))
            count = half;
        else {
            first = middle + 1;
            count -= half + 1;
        }
    }
    return first;
}
