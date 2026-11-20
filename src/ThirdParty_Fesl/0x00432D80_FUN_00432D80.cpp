struct Data { int a,b,c,d; char e; };
struct FUN_00432D80 {
    int pad[4]; Data value; unsigned char initialized;
    void Set(const Data* p);
};
// Copies a supplied value or initializes an empty value.
// FUNCTION: 0x00432D80
void FUN_00432D80::Set(const Data* p)
{
    if (p) {
        const Data* src = (const Data*)(~((p->a != 0) ? ~0u : 0u) & (unsigned)p);
        value = *src;
    } else {
        Data temp = {0,0,0,0,0};
        value = temp;
    }
    initialized = 1;
}



