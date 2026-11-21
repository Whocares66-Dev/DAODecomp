#pragma once

struct GFxState;
typedef void (__thiscall *StateCall)(GFxState*);
struct GFxState {
    int unk0, unk4;
    StateCall* unk8;
};

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int unk4, unk8, unkC;
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};

class GFxFileConstants {};
class GFxSharedState : public GFxFileConstants {
public:
    virtual GFxSharedState* GetStateBag();
    virtual ~GFxSharedState() throw();
    virtual void FUN_0090C2C0(int type, GFxState* state);
    virtual GFxState* FUN_0099E070(int type);
    virtual void FUN_0090C300(GFxState** states, const int* types, unsigned int count);
};

class GFxFontManagerStates : public GRefCountBase<GFxFontManagerStates>, public GFxSharedState {
public:
    GFxFontManagerStates();
    virtual ~GFxFontManagerStates() throw();
    virtual GFxSharedState* GetStateBag();
    virtual GFxState* FUN_0099E070(int type);
    GFxState* unk14;
    GFxState* unk18;
    GFxState* unk1C;
    GFxState* unk20;
    GFxSharedState* unk24;
};
