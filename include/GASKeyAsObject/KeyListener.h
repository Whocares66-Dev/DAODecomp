#pragma once
#include "GRefCountBase.h"
#include "GASObjectInterface.h"
#include <stddef.h>

namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
class RefThing;
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
public:
    int pad18[6];
    GASObject(int) throw();
    virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6();
    virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10();
    virtual void vf11(); virtual void vf12();
    virtual bool vf13(GASEnvironment*, char*, GASValue*);
    virtual void vf15();
};

struct ListenerData
{
    int pad0[18];
    int value48;
    unsigned char value4C;
    int value50;
};
struct Wrapped { void FUN(int, int, int, int, int); };
struct GFxKeyboardState
{
    class IListener : public GRefCountBase<IListener> {};
};
struct GASKeyAsObject : public GASObject
{
    class KeyListener : public GFxKeyboardState::IListener
    {
        union { ListenerData* data; Wrapped* unk10; };
    public:
        KeyListener();
        __forceinline KeyListener(GASKeyAsObject* p) throw() : data((ListenerData*)p) {}
        __forceinline void* operator new(size_t n) throw() { void* p=GMemory::Alloc(n); if (p) { ((int*)p)[1]=0x56471e89; ((unsigned*)p)[2]=0x9fe1234a; } return p; }
        virtual ~KeyListener();
        virtual void vfunction2(int a, int b, int c, int d);
        virtual void vfunction3(int a, int b, int c, int d);
        virtual void vfunction4(int a, bool b, int c);
    };
    virtual ~GASKeyAsObject() throw();
    int unk30,unk34,unk38,unk3C,unk40,unk44,unk48;
    char unk4C; int unk50; int* unk54; RefThing* unk58; KeyListener* unk5C;
    GASKeyAsObject(RefThing*) throw();
};

