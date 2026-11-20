struct FeslInterface {
    virtual void vf0();
    virtual int vf4();
    virtual int vf8();
};
struct FeslObject {
    char pad0[0x70];
    FeslInterface unk70;
    void FUN_0043B6F0();
};
FeslInterface* FUN_0041E260();

// Returns the embedded interface when the service is in an eligible state.
// FUNCTION: 0x0043B8F0
FeslInterface* __fastcall FUN_0043B8F0(FeslObject* self)
{
    if (!FUN_0041E260()) goto fail;
    if (FUN_0041E260()->vf8() == 5) goto success;
    if (FUN_0041E260()->vf8() != 4) {
    fail:
        return 0;
    }
success:
    if (self->unk70.vf4() <= 0) self->FUN_0043B6F0();
    return &self->unk70;
}

