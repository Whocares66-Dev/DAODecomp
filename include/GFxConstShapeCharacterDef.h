#pragma once
#include "GFxState.h"
#include "dao_vc8_intrin.h"
#include <stddef.h>
#include <new>

#include "GFxRenderConfig.h"

#include "GFxResource.h"

#include "gfx/GFxShapeBaseCharacterDef.h"
#include "gfx/GFxConstShapeWithStyles.h"

struct Input;
struct Loader;
struct Tag;
class GFxConstShapeCharacterDef : public GFxShapeBaseCharacterDef
{
  public:
    // slot 0 (the scalar deleting destructor 0x00910970) is the implicit destructor.
    // +0x04 is inherited from GFxResource.
    virtual UInt GetResourceTypeCode() const; // +0x08
    virtual void Display(GFxDisplayContext &context,
                         GFxCharacter *inst); // +0x0C, 0x0094D0C0
    virtual bool DefPointTestLocal(const GPointF &pt, bool testShape = 0,
                                   const GFxCharacter *pinst = 0) const; // +0x10, 0x0094D0D0
    // +0x14: 0x00918370 returns the 16-byte bound at +0x14 by hidden pointer;
    // GFxCharacterDef's slot 5 (after Display, DefPointTestLocal) in the SDK
    // order.
    virtual GRectF GetBoundsLocal() const;     // +0x14
    virtual GRectF GetRectBoundsLocal() const; // +0x18, 0x00918320
    virtual UInt GetVersion() const;           // +0x1C, Stub::ReturnZero 0x004137B0
    virtual GFxCharacter *CreateCharacterInstance(GFxASCharacter *pparent, GFxResourceId rid,
                                                  GFxMovieDefImpl *pbindingImpl); // +0x20, 0x0095B9C0
    virtual void f9();                                                            // +0x24
    virtual void vfunction11(float, GFxRenderConfig *);                           // +0x28
    virtual void f11(GRectF *out) const;                                         // +0x2C, 0x0094A470 forwards to the shape member's bounds
    virtual void vfunction13(int, float);                                         // +0x30
    virtual UInt32 f13() const;                                                 // +0x34, 0x00948D10 forwards to the shape member's ComputeGeometryHash
    virtual void FUN_00948D20(Input *);                                           // +0x38
    virtual void f15();                                                           // +0x3C
    virtual void f16();                                                           // +0x40
    virtual void f17();                                                           // +0x44
    virtual void f18();                                                           // +0x48
    virtual void f19();                                                           // +0x4C
    virtual void f20();                                                           // +0x50

    static void __stdcall FUN_009117E0(Loader *, Tag *);
    // All three stand-in names (shape, resourceData, GFxResource_data) in
    // the individual matches refer to this same embedded object at +0x10.
    GFxConstShapeWithStyles shape;
};

// The loader allocates 0x6C bytes, including the 0x10-byte resource base.
typedef char GFxConstShapeCharacterDef_size_check[sizeof(GFxConstShapeCharacterDef) == 0x6C ? 1 : -1];

struct ResourceKey
{
    unsigned value;
    ResourceKey(unsigned v) : value(v)
    {
    }
    ResourceKey(const ResourceKey &k) : value(k.value)
    {
    }
};

class ResourceTableOwner
{
  public:
    void FUN_0091BB70(ResourceKey, GFxResource *);
};

void __cdecl FUN_009105E0(char *, const char *, ...);

class Stream
{
  public:
    char pad[0x15];
    char flag;
    char pad16[0x12];
    int pos, end, base;
    unsigned char *data;
    void FUN_00915C40(int);
    void FUN_00916750(const float *);
};

struct Config
{
    char pad[0x14];
    float value;
    bool flag;
};

struct ConfigHolder
{
    char pad[0x28];
    Config *config;
};

struct LoaderState
{
    char pad[0x10];
    ConfigHolder *holder;
};

struct Loader
{
    char pad[0x18];
    LoaderState *state;
    char log[0xc];
    ResourceTableOwner *owner;
    int unk2c;
    Stream stream;
    char pad68[0x2e4 - 0x68];
    int unk2e4;
    char pad2e8[0x28];
    Stream *current;
};

struct Tag
{
    int type, unk4, start, length;
};

struct Input
{
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual void f09();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void *f15();
};

