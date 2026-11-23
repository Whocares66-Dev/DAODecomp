#pragma once
#include "GFxState.h"

class GFxFSCommandHandler : public GFxState {
public:
    GFxFSCommandHandler();
    virtual void Callback(int* a, int b, int c) = 0;
};

class EclipseGFxFSCommandHandler : public GFxFSCommandHandler {
public:
    virtual void Callback(int* a, int b, int c);
};
