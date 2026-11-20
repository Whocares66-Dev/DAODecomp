struct GFxFontCacheManagerImpl {
    void* unk0;
    int unk4;
    int unk8;
    int unkC;
    void FUN_00972910();
    struct RenEventHandler {
        void* unk0;
        GFxFontCacheManagerImpl* unk4;
        void FUN_00972970(void*, int);
    };
};

// Clears the cached object when its matching event is received.
// FUNCTION: 0x00972970
void GFxFontCacheManagerImpl::RenEventHandler::FUN_00972970(void* object, int event)
{
    unk4->FUN_00972910();
    if (event == 1 && unk4->unk0 && unk4->unk0 == object) {
        void* p = unk4->unk0;
        ((void (__thiscall *)(void*, void*))(*(void***)p)[32])(p, &unk4->unkC);
        unk4->unk0 = 0;
    }
}
