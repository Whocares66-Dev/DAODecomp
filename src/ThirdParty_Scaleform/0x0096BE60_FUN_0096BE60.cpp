struct GFxResourceData {
    char pad0[0x1c];
    void* p;
};

struct GFxFinal {
    char pad0[0x24];
    int value;
};

struct GFxSpriteDef {
    char pad0[0x10];
    GFxResourceData* GFxResource_data;
    int vfunction23();
};

// FUNCTION: 0x0096BE60
int GFxSpriteDef::vfunction23() {
    return ((GFxFinal*)GFxResource_data->p)->value;
}

