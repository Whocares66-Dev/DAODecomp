#pragma once
#include "GRefCountBase.h"

class GASStringBuiltinManager
{
};

enum GASBuiltinType;
class GASObject;

struct Obj290;

struct Obj290VT
{
    void *a;
    void(__fastcall *f)(Obj290 *, int);
};

struct Obj290
{
    int pad0;
    int pad4;
    Obj290VT *vt;
};

struct M298
{
    int x;
    void FUN_009536D0();
};

struct M278
{
    int x;
    void FUN_00924890();
};

struct M274
{
    int x;
    void FUN_009357B0();
};

struct M270
{
    int x;
    void FUN_009151B0();
};

struct GASStringNode;

// String storage at +0x10, also used by GASActionBuffer's constructor.
struct M10
{
    GASStringNode *node;
    void FUN_009B5D50();
};

class GASGlobalContext : public GRefCountBase<GASGlobalContext>, public GASStringBuiltinManager
{
  public:
    virtual ~GASGlobalContext() throw();
    // 0x00939640: out of line in the game.
    GPtr<GASObject> GetPrototype(GASBuiltinType typeArg) const;
    M10 m10;
    char pad14[0x270 - 0x14];
    M270 m270;
    M274 m274;
    M278 m278;
    char pad27c[0x290 - 0x27C];
    Obj290 *o290;
    char pad294[4];
    M298 m298;
};
