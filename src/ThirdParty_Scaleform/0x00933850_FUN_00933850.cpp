struct FUN_00933850_Object {
    char pad0[0xd8];
    int* items;
    int count;
    int FUN_00933850(int index);
};

// FUNCTION: 0x00933850
int FUN_00933850_Object::FUN_00933850(int index) {
    int difference = count - index;
    if (difference != 0)
        return items[difference - 1];
    return 0;
}
