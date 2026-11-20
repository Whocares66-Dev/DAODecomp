struct GFxSprite_data {
    void FUN_00966320(int, int, int, int);
};
struct GFxSprite {
    int pad[27];
    GFxSprite_data data;
    void vfunction14(int param_1, int* param_2, void* param_3);
};

// FUNCTION: 0x0096CE30
void GFxSprite::vfunction14(int param_1, int* param_2, void* param_3) {
    ((GFxSprite_data*)((char*)this - 0x6c))->FUN_00966320(0, param_1, (int)param_2, (int)param_3);
}
