struct Pair { int a; int b; };
struct Item {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual Pair* GetPair(Pair* out);
};
struct ItemList { Item** data; int count; };
struct Source {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void GetItems(ItemList* out, int index);
};
struct Holder {
    char pad[0x98];
    Source* source;
    // Searches backwards through the source's groups for the item whose pair equals (a, b).
    Item* FUN_00965F90(int* index, int a, int b);
};

// Searches backwards through groups for an item whose returned pair equals (a, b).
// FUNCTION: 0x00965F90
Item* Holder::FUN_00965F90(int* index, int a, int b)
{
    int i = *index - 1;
    if (i < 0) goto missing;
outer: {
        ItemList list;
        source->GetItems(&list, i);
        int j = list.count - 1;
        if (j >= 0) {
            do {
                Item* it = list.data[j];
                Pair tmp;
                Pair* p = it->GetPair(&tmp);
                if (p->b == b && p->a == a) {
                    *index = i;
                    return it;
                }
            } while (--j >= 0);
        }
        if (--i >= 0) goto outer;
    }
missing:
    *index = i;
    return 0;
}
