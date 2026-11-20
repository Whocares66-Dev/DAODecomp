struct FUN_00987A30_Object { int pad0[5]; int unk14; int* Get(int* result, int key, int* distance); };

struct FUN_00991480_Owner {
    int pad0[4];
    FUN_00987A30_Object* obj;
    // Looks up key in obj and returns its distance from the entry's base, or -1 when not found.
    int FUN_00991480(int key);
};

// FUNCTION: 0x00991480
int FUN_00991480_Owner::FUN_00991480(int key) {
    int distance = -1;
    int result[2];
    obj->Get(result, key, &distance);
    if (result[0] != 0 && result[1] >= 0 && result[1] < *(int*)(result[0] + 4)) {
        return key - distance;
    }
    return -1;
}
