struct GFxResourceData { void FUN_0094AA90(float a, int b, float c); };
class GFxConstShapeCharacterDef { char pad0[0x10]; GFxResourceData GFxResource_data; public: void vfunction11(float, int); };
extern float DAT_00AE752C;
// FUNCTION: 0x0094C510
void GFxConstShapeCharacterDef::vfunction11(float param_1, int param_2) {
    GFxResource_data.FUN_0094AA90(param_1, param_2, DAT_00AE752C);
}
