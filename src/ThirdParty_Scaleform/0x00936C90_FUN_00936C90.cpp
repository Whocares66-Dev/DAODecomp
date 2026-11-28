struct Entry
{
    int a, b, c;
};
struct Buffer
{
    int *data;
    int count;
    void FUN_00934B50(int n);
};
struct Owner
{
    char pad0[0xb4];
    Buffer entries;
    void FUN_00936C90(const Entry &value);
};
// FUNCTION: 0x00936C90
void Owner::FUN_00936C90(const Entry &value)
{
    unsigned n = entries.count + 1;
    entries.FUN_00934B50(n);
    Entry *dst = (Entry *)entries.data + n - 1;
    *dst = value;
}
