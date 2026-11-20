struct FUN_0090EF60 {
    virtual void vf();
    int FUN_0090EF10(int count, int* result);
};
int __stdcall FUN_0090E7B0(int* value);

// Repeatedly resolves the next value from the object and returns the final value.
// FUNCTION: 0x0090EF10
int FUN_0090EF60::FUN_0090EF10(int count, int* result)
{
    int remaining = count;
    count = *(int*)this + 0xC;
    int found;
    do {
        found = FUN_0090E7B0(&count);
        --remaining;
        if (found == 0)
            return 0;
    } while (remaining >= 0);
    *result = count;
    return found;
}
