struct Px8BC7E0Entry
{
    int pad0[10];
    int value28;
    int pad2c[19];
    int key78;
};
struct Px8BC7E0Owner
{
    int pad0[16];
    Px8BC7E0Entry **begin;
    Px8BC7E0Entry **end;
};
struct Wrapper
{
    Px8BC7E0Owner *owner;
    int FUN_008BC7E0(int key);
};
// Searches entries for the key and returns the associated value.
// FUNCTION: 0x008BC7E0
int Wrapper::FUN_008BC7E0(int key)
{
    int result = 0;
    Px8BC7E0Owner *p = owner;
    if (p && key)
    {
        unsigned i = 0;
        unsigned count = p->end - p->begin;
        if (i < count)
        {
            Px8BC7E0Entry **it = (Px8BC7E0Entry * *volatile &)p->begin;
            do
            {
                Px8BC7E0Entry *e = *it;
                if (e->key78 == key)
                {
                    result = e->value28;
                    break;
                }
                ++i;
                ++it;
            } while (i < (unsigned)((Px8BC7E0Entry * *volatile &)p->end - p->begin));
        }
    }
    return result;
}
