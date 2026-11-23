#pragma once
#include "GRefCountBase.h"

class GFxState : public GRefCountBase<GFxState> {
public:
    virtual ~GFxState() throw();
    int unk10;
};

class GFxFSCommandHandler : public GFxState {
public:
    GFxFSCommandHandler();
    virtual void Callback(int* a, int b, int c) = 0;
};

class EclipseGFxFSCommandHandler : public GFxFSCommandHandler {
public:
    virtual void Callback(int* a, int b, int c);
};
