#pragma once

#include <windows.h>

struct RCPtr { int* p; void Assign(const RCPtr&); };

struct Ref { int unk0, unk4; struct VTable { void (__thiscall *add)(Ref*); void (__fastcall *release)(Ref*, int); } *vt; };

class GRefCountBaseImpl { public: GRefCountBaseImpl(); bool SetRefCountMode(unsigned); virtual ~GRefCountBaseImpl() throw() {} int unk4; int unk8; int unkC; };

template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};

class GFxSystemFontResourceKey : public GRefCountBase<GFxSystemFontResourceKey> {
public:
    GFxSystemFontResourceKey(char*, unsigned, Ref*) throw();
    virtual ~GFxSystemFontResourceKey() throw();
    Ref* unk10;
    RCPtr unk14;
    int unk18;
};



