struct ScaleformData {
    int pad0[25];
    unsigned char flags : 1;
};
struct ScaleformMiddle { int pad0[71]; ScaleformData* data; };
struct ScaleformFallback {
    int pad0[20];
    unsigned char padFlags : 3;
    unsigned char flags : 1;
};
struct ScaleformObject {
    int pad0[38];
    ScaleformFallback* fallback;
    ScaleformMiddle* middle;
    unsigned char FUN_00920730();
};

// FUNCTION: 0x00920730
unsigned char ScaleformObject::FUN_00920730() {
    ScaleformData* data = middle->data;
    if (data != 0)
        return data->flags;
    return fallback->flags;
}
