struct UnknownArchive;
struct UnknownObject {
    virtual void v0();
    virtual void v1();
    virtual void v2(int);
};
struct UnknownArchive {
    int unk0;
    int unk4;
    unsigned short FUN_00A0F520(const char*, int, int);
};
struct UnknownParameters {
    void FUN_00A10B90(UnknownArchive*);
};
void __cdecl FUN_00A11620(UnknownArchive*, UnknownObject**);
// Reads link function parameters and releases a legacy object when needed.
// FUNCTION: 0x00A118E0
UnknownArchive* __cdecl FUN_00A118E0(UnknownArchive* archive, UnknownParameters* params)
{
    unsigned short version = archive->FUN_00A0F520("FxLinkFnParameters", 1, 1);
    params->FUN_00A10B90(archive);
    if ((archive->unk4 == 0 || archive->unk4 == 1) && version < 1) {
        UnknownObject* object = 0;
        FUN_00A11620(archive, &object);
        if (object) object->v2(1);
    }
    return archive;
}

