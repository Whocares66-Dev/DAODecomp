struct Key
{
    unsigned a;
    unsigned short b;
    unsigned char c, d, e, f, g;
    signed char h;
};
struct Entry
{
    int next;
    Key key;
    int extra;
};
struct Table
{
    int unused;
    unsigned mask;
    Entry entries[1];
};
struct HashTable
{
    Table *table;
    unsigned FUN_009DD520(const Key *key, unsigned index);
};
static __forceinline unsigned hash(const Key &k)
{
    return (k.h & 0xffu) ^ (k.f * 2u) ^ k.g ^ k.e ^ k.d ^ k.c ^ k.b ^ (k.a >> 6) ^ k.a;
}
// Finds a key in a hash bucket's chain.
// FUNCTION: 0x009DD520
unsigned HashTable::FUN_009DD520(const Key *key, unsigned index)
{
    unsigned result = index;
    Table *t = table;
    Entry *e = &t->entries[result];
    if (e->next != -2 && (hash(e->key) & t->mask) == index)
    {
        do
        {
            if ((hash(e->key) & t->mask) == index && e->key.a == key->a && e->key.b == key->b && e->key.c == key->c &&
                e->key.d == key->d && e->key.e == key->e && e->key.f == key->f && e->key.g == key->g &&
                e->key.h == key->h)
                return result;
            result = e->next;
            if (result == -1)
                break;
            e = &t->entries[result];
        } while (true);
    }
    return -1;
}
