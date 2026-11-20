struct T {
    int pad0[5];
    int* first;
    unsigned count;

    int* FUN_00922930(void* key);
};

// FUNCTION: 0x00922930
int* T::FUN_00922930(void* key) {
    int* base = first;
    int index = ((int)key - (int)base) >> 4;
    if ((unsigned)(index + 1) < count && *(int*)((char*)base + index * 16 + 0x14) == *(int*)((char*)key + 4))
        return (int*)((char*)base + index * 16 + 0x10);
    return 0;
}
