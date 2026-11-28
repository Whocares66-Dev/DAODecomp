class FUN_009A02A0_Class
{
  public:
    void FUN_009A02A0(unsigned char);
};
struct Entry
{
    int type;
    const wchar_t *text;
    unsigned length;
};
struct Entries
{
    Entry *entries;
    unsigned count;
};
struct Objects
{
    FUN_009A02A0_Class **objects;
    unsigned count;
};
int __cdecl FUN_00985880(const wchar_t *, const char *, int);
// Applies a parsed boolean value to each object in the collection.
// FUNCTION: 0x009AA5C0
void __stdcall FUN_009AA5C0(Objects *objects, Entries *entries)
{
    unsigned index = 0;
    if (entries->entries[0].type == 2)
    {
        index = 1;
        if (entries->count < 2)
            return;
    }
    Entry *entry = &entries->entries[index];
    if (entry->type == 0 || (entry->type == 1 && entry->length > 2))
    {
        unsigned length = entry->length;
        const wchar_t *text = entry->text;
        if (entry->type == 1)
        {
            text = (const wchar_t *)((const char *)text + 2);
            length -= 2;
        }
        unsigned n = length < 4 ? length : 4;
        if (FUN_00985880(text, "true", n) == 0)
        {
            for (unsigned i = 0; i < objects->count; ++i)
                objects->objects[i]->FUN_009A02A0(1);
        }
        else
        {
            n = length < 5 ? length : 5;
            if (FUN_00985880(text, "false", n) == 0)
                for (unsigned i = 0; i < objects->count; ++i)
                    objects->objects[i]->FUN_009A02A0(0);
        }
    }
}
