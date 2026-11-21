#pragma once

struct ListenerData
{
    int pad0[18];
    int value48;
    unsigned char value4C;
    int value50;
};
struct Wrapped { void FUN(int, int, int, int, int); };
class GRefCountBaseImpl
{
public:
    virtual ~GRefCountBaseImpl();
    int unk04;
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
struct GFxKeyboardState
{
    class IListener : public GRefCountBase<IListener> {};
};
struct GASKeyAsObject
{
    class KeyListener : public GFxKeyboardState::IListener
    {
        char pad08[8];
        union { ListenerData* data; Wrapped* unk10; };
    public:
        KeyListener();
        virtual ~KeyListener();
        virtual void vfunction2(int a, int b, int c, int d);
        virtual void vfunction3(int a, int b, int c, int d);
        virtual void vfunction4(int a, bool b, int c);
    };
};

