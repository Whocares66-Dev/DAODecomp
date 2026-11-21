#pragma once

class GRenderer {
public:
class EventHandler {
public:
    virtual ~EventHandler() {}
    virtual void FUN_00972970(void*, int) {}
};
};

struct GFxFontCacheManagerImpl {
    void* unk0;
    int unk4;
    int unk8;
    int unkC;
    void FUN_00972910();
    struct RenEventHandler : public GRenderer::EventHandler {
        GFxFontCacheManagerImpl* unk4;
        virtual void FUN_00972970(void*, int);
    };
};

