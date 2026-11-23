#pragma once
#include "GRefCountBase.h"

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
struct GASKeyAsObject
{
    class KeyListener : public GFxKeyboardState::IListener
    {
        union { ListenerData* data; Wrapped* unk10; };
    public:
        KeyListener();
        virtual ~KeyListener();
        virtual void vfunction2(int a, int b, int c, int d);
        virtual void vfunction3(int a, int b, int c, int d);
        virtual void vfunction4(int a, bool b, int c);
    };
};

