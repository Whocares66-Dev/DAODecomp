#pragma once

#include <GRenderer/EventHandler.h>

struct GFxFontCacheManagerImpl {
    GFxFontCacheManagerImpl() throw();
    void* unk0;
    int unk4;
    int unk8;
    int unkC;
    void FUN_00972910();
    struct RenEventHandler : public GRenderer::EventHandler {
        GFxFontCacheManagerImpl* unk4;
        virtual void vf04(GRenderer*, int);
    };
};

