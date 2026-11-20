struct ScaleformLookup {
    int* entries;
    int FUN_009DAC30(int value);
    int FUN_009DAC60(int value);
};
// FUNCTION: 0x009DAC60
int ScaleformLookup::FUN_009DAC60(int value) {
    int index = FUN_009DAC30(value);
    if (index != -1) {
        int item = *(int*)((char*)entries + index * 8 + 4);
        if (*(int*)(item + 0x18) == value)
            return item;
    }
    return 0;
}
