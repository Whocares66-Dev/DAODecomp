// Less-than on two 0x60-byte values passed by value: calls the global compare function pointer.
struct Key60 { int d[24]; };
extern int (*PTR_FUN_00bf1e10)(const Key60*, const Key60*);

// FUNCTION: 0x00437BD0
char FUN_00437BD0(Key60 a, Key60 b)
{
    return PTR_FUN_00bf1e10(&a, &b) < 0;
}
