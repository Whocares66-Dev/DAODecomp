struct Entry
{
    int pad0[10];
    int value28;
    int pad2c[19];
    int key78;
};
struct Owner
{
    int pad0[16];
    Entry **begin;
    Entry **end;
};
struct Wrapper
{
    Owner *owner;
    int FUN_008BC7E0(int key);
};
// Searches entries for the key and returns the associated value.
// FUNCTION: 0x008BC7E0
int Wrapper::FUN_008BC7E0(int key)
{
    int result = 0;
    Owner *p = owner;
    if (p && key)
    {
        unsigned i = 0;
        unsigned count = p->end - p->begin;
        if (i < count)
        {
            Entry **it = (Entry * *volatile &)p->begin;
            do
            {
                Entry *e = *it;
                if (e->key78 == key)
                {
                    result = e->value28;
                    break;
                }
                ++i;
                ++it;
            } while (i < (unsigned)((Entry * *volatile &)p->end - p->begin));
        }
    }
    return result;
}
