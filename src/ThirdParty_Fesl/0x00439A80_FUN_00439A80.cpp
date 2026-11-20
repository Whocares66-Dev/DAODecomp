struct Obj { int pad[16]; };
struct Entry { bool FUN_00439950(int, int, int); };
struct Container { int pad[16]; int* begin; int* end; 
    bool FUN_00439A80(int key, int a, int b, int c);
};
// Checks each entry for the key and forwards the matching entry's fields.
// FUNCTION: 0x00439A80
bool Container::FUN_00439A80(int key, int a, int b, int c) {
    register int wanted = key;
    int* p = begin;
    int* e = end;
    while (p != e) {
        Entry* data = (Entry*)((char*)p + 0x10);
        if (p[28] == wanted) return data->FUN_00439950(a, b, c);
        p = (int*)((char*)p + 0x88);
    }
    return false;
}
