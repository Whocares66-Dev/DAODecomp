typedef struct {
    int pad[11];
    void (__cdecl *callback)(float);
    float unk30;
    int unk34;
    float unk38, unk3C, unk40;
    void* FUN_00A0E2E0(void*);
} FaceFXObject;
extern void __cdecl FUN_00A0DF50(FaceFXObject*, void*);
// Advances progress and calls the callback when the interval has elapsed.
// FUNCTION: 0x00A0E2E0
void* FaceFXObject::FUN_00A0E2E0(void* arg) {
    FUN_00A0DF50(this, arg);
    if (callback) {
        unk34 += 2;
        float value = (float)unk34 / unk38;
        unk3C = value;
        if (value - unk40 >= unk30) {
            callback(value);
            unk40 = unk3C;
        }
    }
    return this;
}
