#pragma once
#include "GRefCountBase.h"

namespace GUI {
struct ImageCreateInfo;
}

struct GUI::ImageCreateInfo {
    int type;
};

class GFxState : public GRefCountBase<GFxState> {
public:
    virtual ~GFxState() throw();
    int unk10;
};

class GFxImageCreator : public GFxState {
public:
    virtual void* CreateImage(GUI::ImageCreateInfo& createInfo);
};

class EclipseGFxImageCreator : public GFxImageCreator {
public:
    virtual void* CreateImage(GUI::ImageCreateInfo& createInfo);  // override slot 1, matched, 0x00512310
};


