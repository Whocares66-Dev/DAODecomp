struct Ref
{
    int pad[4];
    unsigned hash;
};
struct Obj
{
    int next;
    Ref *ref;
    int payload[4];
    Obj(const Obj &);
};
struct ScaleformThing
{
    void Destroy();
};
struct Table
{
    int count;
    unsigned mask;
    Obj entries[1];
};
struct HashTable
{
    Table *table;
    void FUN_0099BB80(Ref **key);
};
// Removes a matching reference from the chained hash table.
// FUNCTION: 0x0099BB80
void HashTable::FUN_0099BB80(Ref **key)
{
    Table *t = table;
    if (!t)
        return;
    Ref *k = *key;
    unsigned mask = t->mask;
    unsigned hash = k->hash & mask;
    unsigned i = hash;
    Obj *e = &t->entries[i];
    if (e->next == -2 || (e->ref->hash & mask) != hash)
        return;
    *(volatile unsigned *)&key = hash;
    unsigned prev = -1;
    while ((e->ref->hash & mask) != (unsigned)key || e->ref != k)
    {
        prev = i;
        i = e->next;
        if (i == -1)
            return;
        e = &t->entries[i];
    }
    if ((unsigned)key == i)
    {
        unsigned next = e->next;
        if (next != -1)
        {
            Obj *n = &t->entries[next];
            ((ScaleformThing *)e)->Destroy();
            e->Obj::Obj(*n);
            e = n;
        }
    }
    else
        t->entries[prev].next = e->next;
    ((ScaleformThing *)e)->Destroy();
    --table->count;
}
