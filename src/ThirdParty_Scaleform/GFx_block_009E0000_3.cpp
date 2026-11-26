
struct Node { int a,b,c,d,e,f,g; };
struct Storage { unsigned count, capacity, unk8; Node** blocks; void FUN_009E27D0(unsigned); };
struct Point { int x,y,z; };
// Splits a stored node into two children using the supplied coordinates.

struct Array { int count; int unk4; void** data; };
__forceinline void** element(Array* a, int i) { return &a->data[i]; }
// Finds the insertion position using the supplied comparison.

struct Entry { int unk0, unk4, unk8; };
struct Container { int unk0, unk4; Entry* unk8; };
struct Iterator {
    Container* unk0; int unk4, unk8, unkC; Entry* unk10; int unk14, unk18, unk1C; bool unk20;
    bool FUN_009E3900(int (__cdecl *callback)(Entry*));
};
// Advances the iterator and computes the current value with a callback.

struct Pair24 { unsigned a,b,c,d,e,f; };

// From src/ThirdParty_Scaleform/0x009E2E10_FUN_009E2E10.cpp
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

// From src/ThirdParty_Scaleform/0x009E37C0_FUN_009E37C0.cpp
// FUNCTION: 0x009E37C0
int FUN_009E37C0(int* obj)
{
    return *(int*)(*obj + 0x28);
}

// From src/ThirdParty_Scaleform/0x009E38B0_FUN_009E38B0.cpp
// FUNCTION: 0x009E38B0
int FUN_009E38B0(Array* array, void** key, bool (__cdecl *compare)(void*, void*)) {
    int first = 0;
    int count = array->count;
    while (count > 0) {
        int half = count >> 1;
        int middle = first + half;
        if (compare(*key, *element(array, middle)))
            count = half;
        else {
            first = middle + 1;
            count -= half + 1;
        }
    }
    return first;
}

// From src/ThirdParty_Scaleform/0x009E3900_FUN_009E3900.cpp
// FUNCTION: 0x009E3900
bool Iterator::FUN_009E3900(int (__cdecl *callback)(Entry*)) {
    unk20 = false;
    if (unk8) {
        --unk8;
        unk14 = unk18;
        int index = unk4++;
        unk10 = &unk0->unk8[index];
        unk18 = unk8 ? unk0->unk8[unk4].unk8 : unkC;
        unk1C = callback(unk10);
        return true;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x009E3BF0_FUN_009E3BF0.cpp
// FUNCTION: 0x009E3BF0
void FUN_009E3BF0(Pair24* first, Pair24* second) {
    Pair24 temp = *first;
    *first = *second;
    *second = temp;
}
