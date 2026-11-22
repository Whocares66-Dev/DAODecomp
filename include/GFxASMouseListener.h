#pragma once

namespace ECMemory {
void __cdecl Free(void*);
}

struct GASCFunctionObject;

// The executable's listener interface has no bases or data members.
// Slot zero is its deleting destructor; the remaining slots are pure.
class GFxASMouseListener {
public:
    virtual ~GFxASMouseListener() throw() {}
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    GFxASMouseListener* DeletingDestructor(unsigned char flags);

    // The class index assigns this cleanup here. Its argument is the enclosing object.
    static void __fastcall FUN_009C02A0(GASCFunctionObject* object);
};

struct GASCFunctionObject { ~GASCFunctionObject() throw(); };

template<class T> struct GArrayDataBase {
    T* value;
    unsigned size;
    unsigned capacity;
    void Clear() throw();
    void FUN_00924580(int) throw();
};

struct State;
void __fastcall FUN_00980BF0(State*) throw();

namespace GMemory {
void __stdcall Free(void*) throw();
}
