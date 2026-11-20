struct GFxSpriteData { void FUN_00966320(int, int, int, int); };
struct GFxSprite { void vfunction7(int, int, int*); };
// FUNCTION: 0x0096CE10
void GFxSprite::vfunction7(int param_1, int param_2, int* param_3) {
    ((GFxSpriteData*)((char*)this - 0x6c))->FUN_00966320(param_1, 0, param_2, (int)param_3);
}
