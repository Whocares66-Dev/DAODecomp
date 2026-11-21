#pragma once

class CommandTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual int Slot2(void* a, void* b);
};
class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl();
    int refCount;
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxStyledText : public GRefCountBase<GFxStyledText> {
public:
    virtual ~GFxStyledText();
    virtual void FUN_00990AA0(int, int, int);
    virtual void vf08(int, int, int);
    virtual void FUN_00990AB0(int, int);
    virtual void vf10(int, int, int);
    virtual int Start(void*, void*);
    virtual void vf18();
    char pad08[0x24];
};
class GFxTextDocView {
public:
    class DocumentText : public GFxStyledText {
    public:
        virtual void FUN_00990AA0(int, int, int);
        virtual void vf08(int, int, int);
        virtual void FUN_00990AB0(int, int);
        virtual int Start(void*, void*);
        union {
            CommandTarget* target;
            struct {
                struct {
                    void* slot0;
                    void (__thiscall *slot1)(void*, int);
                } *vtable;
            } *unk2C;
        };
    };
};
