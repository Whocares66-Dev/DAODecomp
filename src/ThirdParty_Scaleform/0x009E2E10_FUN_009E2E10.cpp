struct Node { int a,b,c,d,e,f,g; };
struct Storage { unsigned count, capacity, unk8; Node** blocks; void FUN_009E27D0(unsigned); };
struct Point { int x,y,z; };
// Splits a stored node into two children using the supplied coordinates.
// FUNCTION: 0x009E2E10
void __fastcall FUN_009E2E10(char* self, void*, unsigned index, const Point* point) {
    Node* node = &(*(Node***)(self + 0x5c))[index >> 8][index & 255];
    Node a = *node;
    Node b = *node;
    int x = point->x;
    int y = point->y;
    a.a += x;
    a.c -= x;
    a.d = y;
    b.b += y;
    b.d -= y;
    Storage* storage = (Storage*)(self + 0x50);
    unsigned i = storage->count >> 8;
    if (i >= storage->capacity) storage->FUN_009E27D0(i);
    storage->blocks[i][storage->count & 255] = a;
    ++storage->count;
    i = *(volatile unsigned*)&storage->count; i >>= 8;
    if (i >= storage->capacity) storage->FUN_009E27D0(i);
    storage->blocks[i][storage->count & 255] = b;
    ++storage->count;
    node->c = point->x;
    node->d = point->y;
    node->e = point->z;
    node->f = storage->count - 2;
    node->g = storage->count - 1;
}





