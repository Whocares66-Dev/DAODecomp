#pragma once

class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl();
    int unk4, unk8, unkC;
};

template<class T> class GRefCountBase : public GRefCountBaseImpl { public: GRefCountBase(); };

class GFxState : public GRefCountBase<GFxState> {
public:

    virtual ~GFxState();
};

class GFxExternalInterface : public GFxState { public: GFxExternalInterface(); };

class EclipseGFxExternalInterface : public GFxExternalInterface {
public:
    virtual void Callback(int a, int b, int c, int d);
};


