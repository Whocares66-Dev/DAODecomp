#pragma once
#include "GFxFont.h"
#include <windows.h>
#include <string.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
struct Rect
{
    float x1, y1, x2, y2;
};
struct Glyph
{
    float width;
    short x, y;
    unsigned short w, h;
};
struct Shape
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void GetBounds(Rect *);
};
class GRefCountedObject
{
  public:
    void AddRef();
};
struct Node;
struct NodeOps
{
    void *f0;
    void(__fastcall *release)(Node *, int);
};
struct Node
{
    int a, b;
    NodeOps *ops;
};
struct Table;
void __fastcall FUN_0090B3D0(Table **);
struct Buf28
{
    void *data;
    unsigned count, capacity;
    __forceinline Buf28() : data(0), count(0), capacity(0)
    {
    }
    __forceinline Buf28(int)
    {
    }
    void Reset(int);
};
template <class T> struct GArrayDataBase
{
    T *data;
    unsigned count, capacity;
    __forceinline GArrayDataBase() : data(0), count(0), capacity(0)
    {
    }
    __forceinline GArrayDataBase(int)
    {
    }
    void Clear();
};
struct HEntry
{
    int next;
    unsigned short key, value;
};
struct HTable
{
    int unk0;
    unsigned mask;
    HEntry entries[1];
};
struct HashIndex
{
    HTable *table;
    unsigned FUN_00960E10(const unsigned short *, unsigned);
};
struct DAOHashTable
{
    int unk0;
    unsigned mask;
};
class DAOHashOwner
{
  public:
    DAOHashTable *table;
    int Lookup(const unsigned char *);
    void Destroy();
};
extern float DAT_00B4CC88;
class GFxFontData : public GFxFont
{
  public:
    GFxFontData() throw();
    GFxFontData(const char *, unsigned) throw();
    virtual ~GFxFontData() throw();
    virtual GFxFont *GetTechnique();
    virtual void vf08(void *);
    virtual int vf0C(unsigned short);
    virtual void vf10();
    virtual void vf14();
    virtual GRefCountedObject *Get(unsigned, unsigned);
    virtual void vf1C();
    virtual float vfunction9(unsigned);
    virtual float vfunction10(unsigned, unsigned);
    virtual float vfunction11(unsigned);
    virtual float vfunction12(unsigned);
    virtual Rect *vf30(unsigned, Rect *);
    virtual int GetColumnCount();
    virtual const char *vf38() const;
    virtual bool vf3C();
    virtual void *GetCharRanges(void *);
    char *unk20;
    Node *unk24;
    Buf28 unk28;
    union {
        Table *table;
        HashIndex data;
    };
    GArrayDataBase<Glyph> glyphArray;
    DAOHashOwner fontData;
};
