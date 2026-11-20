struct FUN_009AF4E0_Class {
    int* data;
    unsigned size;
    int pad[27];
    unsigned char flags;
    unsigned char pad75[3];
    unsigned Get(unsigned index);
};

// FUNCTION: 0x009AF4E0
unsigned FUN_009AF4E0_Class::Get(unsigned index)
{
    if (index >= size)
        return 0;
    unsigned value = data[index];
    flags |= 1;
    return value;
}
