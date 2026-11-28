struct Arg;
struct Wrapper
{
    int FUN_0099DF80(Arg *);
};
struct Entry
{
    int next;
    int hash;
    Wrapper value;
};
struct Table
{
    int pad[2];
    Entry entries[1];
};
// Finds a matching entry in a chain indexed by the supplied hash.
// FUNCTION: 0x0099EAD0
int __fastcall FUN_0099EAD0(Table **table, void *, Arg *arg, int hash)
{
    Entry *entry = &(*table)->entries[hash];
    int index = hash;
    if (entry->next != -2 && entry->hash == hash)
    {
        do
        {
            if (entry->hash == hash && (char)entry->value.FUN_0099DF80(arg))
                return index;
            index = entry->next;
            if (index == -1)
                break;
            entry = &(*table)->entries[index];
        } while (true);
    }
    return -1;
}
