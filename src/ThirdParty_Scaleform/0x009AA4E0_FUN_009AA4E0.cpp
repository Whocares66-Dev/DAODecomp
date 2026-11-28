struct Obj
{
    void FUN_009A0E20(unsigned char);
};
struct Array
{
    Obj **data;
    unsigned size;
};
struct Entry
{
    int type;
    const wchar_t *text;
    unsigned length;
};
struct Entries
{
    Entry *data;
    unsigned size;
};
int __cdecl FUN_00985880(const wchar_t *, const char *, int);
// Applies normal or bold styling to each object based on the supplied entry.
// FUNCTION: 0x009AA4E0
void __stdcall FUN_009AA4E0(Array *objects, Entries *entries)
{
    unsigned index = 0;
    if (entries->data[0].type == 2)
    {
        index = 1;
        if (entries->size < 2)
            return;
    }
    Entry *entry = &entries->data[index];
    int type = entry->type;
    if (type != 0 && (type != 1 || entry->length <= 2))
        return;
    unsigned length = entry->length;
    const wchar_t *text = entry->text;
    if (type == 1)
    {
        text += 1;
        length -= 2;
    }
    unsigned n = length < 6 ? length : 6;
    if (FUN_00985880(text, "normal", n) == 0)
    {
        for (unsigned i = 0; i < objects->size; ++i)
            objects->data[i]->FUN_009A0E20(0);
    }
    else
    {
        if (length >= 4)
            length = 4;
        if (FUN_00985880(text, "bold", length) == 0)
        {
            for (unsigned i = 0; i < objects->size; ++i)
                objects->data[i]->FUN_009A0E20(1);
        }
    }
}
