struct Entry { int pad[2]; int key; Entry* next; };
struct Query { int pad[6]; int key; };
extern Entry* DAT_00BF13B0;
// FUNCTION: 0x00428B60
Entry* __stdcall FUN_00428B60(Query* query)
{
    int key = query->key;
    if (key == -1)
        return 0;
    Entry** link = &DAT_00BF13B0;
    Entry* item = DAT_00BF13B0;
    while (item != 0) {
        if (item->key == key)
            return *link;
        ++link;
        item = *link;
    }
    return 0;
}
