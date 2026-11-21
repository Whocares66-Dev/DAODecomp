struct FUN_009DB770_This { void FUN_009DB770(); };
struct GFxSprite {
    char pad0[0x1b4];
    FUN_009DB770_This* unk1B4;
    void FUN_00966B30(bool);
    void FUN_00969080();
};
// Calls the sprite helper, then forwards to the object at offset 0x1b4.
// FUNCTION: 0x00969080
void GFxSprite::FUN_00969080() {
    FUN_00966B30(true);
    unk1B4->FUN_009DB770();
}
