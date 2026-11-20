struct Key { int a, b; };
struct Item { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void GetKey(Key*); };
struct Node { virtual void f0(); virtual Item* Get(); Node* next; };

// Searches the linked items for a matching nonzero key.
// FUNCTION: 0x00442810
Item* __fastcall FUN_00442810(void* context, void*, Key* key) {
    Item* result = 0;
    if (!key) return 0;
    Node* node = *(Node**)((char*)context + 0x18);
    while (node && !result) {
        Item* item = 0;
        if (node) { item = node->Get(); node = node->next; }
        Key k;
        item->GetKey(&k);
        if ((k.b | k.a) && k.a == key->a && k.b == key->b) result = item;
    }
    return result;
}



