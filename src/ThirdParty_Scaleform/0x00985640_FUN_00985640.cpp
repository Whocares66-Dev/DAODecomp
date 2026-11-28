struct Fields
{
    int FUN_00984EC0(Fields *value);
};
struct Entry
{
    int next;
    int hash;
    Fields *value;
};
struct Entries
{
    int pad[2];
    Entry entries[1];
};
struct Table
{
    Entries *entries;
};

// Searches a chain of entries for a matching value.
// FUNCTION: 0x00985640
int __fastcall FUN_00985640(Table *self, void *, Fields **key, int hash)
{
    Entry *entry = &self->entries->entries[hash];
    int index = hash;
    if (entry->next != -2 && entry->hash == hash)
    {
        do
        {
            if (entry->hash == hash)
            {
                Fields *candidate = entry->value;
                Fields *other = *key;
                if ((char)candidate->FUN_00984EC0(other))
                    return index;
            }
            index = entry->next;
            if (index == -1)
                break;
            entry = &self->entries->entries[index];
        } while (true);
    }
    return -1;
}
