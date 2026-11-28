#pragma once
#include "gfx/GRefCount.h"
#include "GFxKeyboardState.h"
#include "GASObjectInterface.h"
#include <stddef.h>

class RefThing;
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    int pad18[6];
    GASObject(int) throw();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf15();
};

struct ListenerData
{
    int pad0[18];
    int value48;
    unsigned char value4C;
    int value50;
};
struct Wrapped
{
    void FUN(int, int, UByte, UInt32, int);
};
struct GASKeyAsObject : public GASObject
{
    class KeyListener : public GFxKeyboardState::IListener
    {
        union {
            ListenerData *data;
            Wrapped *unk10;
        };

      public:
        KeyListener();
        __forceinline KeyListener(GASKeyAsObject *p) throw() : data((ListenerData *)p)
        {
        }
        __forceinline void *operator new(size_t n) throw()
        {
            void *p = GMemory::Alloc(n);
            if (p)
            {
                ((int *)p)[1] = 0x56471e89;
                ((unsigned *)p)[2] = 0x9fe1234a;
            }
            return p;
        }
        virtual ~KeyListener()
        {
        }
        virtual void OnKeyDown(GASStringContext *sc, int code, UByte ascii,
                               UInt32 wcharCode); // slot 1, 0x00938FB0
        virtual void OnKeyUp(GASStringContext *sc, int code, UByte ascii,
                             UInt32 wcharCode); // slot 2, 0x00938FE0
        virtual void Update(int code, UByte ascii,
                            UInt32 wcharCode); // slot 3, 0x009341E0 (vftable 0x00B4AA38, 4 slots)
    };
    virtual ~GASKeyAsObject() throw();
    int unk30, unk34, unk38, unk3C, unk40, unk44, unk48;
    char unk4C;
    int unk50;
    int *unk54;
    RefThing *unk58;
    KeyListener *unk5C;
    GASKeyAsObject(RefThing *) throw();
};
