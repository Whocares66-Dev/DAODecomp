struct GRectFloat {};
struct GMatrix2D {
    void EncloseTransform(GRectFloat* source, GRectFloat* destination);
};
struct FUN_009966E0_owner {
    int pad[62];
    int* FUN_009966E0();
};
struct GFxEditTextCharacter {
    int pad[39];
    FUN_009966E0_owner* owner;
    GRectFloat* vfunction11(GRectFloat* rect, GMatrix2D* matrix);
};

// FUNCTION: 0x0092C050
GRectFloat* GFxEditTextCharacter::vfunction11(GRectFloat* rect, GMatrix2D* matrix) {
    GRectFloat* result = (GRectFloat*)owner->FUN_009966E0();
    matrix->EncloseTransform(rect, result);
    return rect;
}
