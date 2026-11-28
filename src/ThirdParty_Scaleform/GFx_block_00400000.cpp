#include <new>

// best attempt, score 4 (0 = match), Claude Haiku (subscription): Best
// candidate scratch/0x00401D50/v6.cpp: this->GEvent::GEvent(false, false);
// gives 0 bytes differing from the original (10 bytes, push 0; push 0; call
// 0x417710; ret). Score 4 only from one reference problem: daocheck reports the
// callee 0x00417710 as WRONG, comparing our name GEvent::GEvent with the
// library name, which it shows as the raw mangled symbol ??0GEvent@@QAE@_N0@Z
// (it is not split into class and member). This looks like a naming
// inconsistency on the library side (addr-lib name for 0x00417710 stored
// mangled), not a code problem; for the coordinator to check and send to
// addr-lib-agent. Also: the function's own name is a closure
// (??_FGEvent@@QAEXXZ), we use DefaultConstructorClosure as a member name.
// Rejected: new (this) GEvent(false,false) adds a null test (placement new),
// and an extra stack temporary (GEvent::GEvent(false,false) as a statement)
// changes the bytes.

class GEvent
{
  public:
    GEvent(bool a, bool b);
    void DefaultConstructorClosure();
};

// best attempt, score 4 (0 = match), Claude Haiku (subscription): score 4: 0
// bytes differ; the only report is the callee name check. The candidate calls
// the constructor as this->GThread::GThread(0x20000, -1) (declared
// GThread(unsigned int, int) throw()); the checker wants the callee declared
// with the address library's text ??0GThread@@QAE@IH@Z, which C++ cannot spell.
// NAME: 0x00418AE0 ??0GThread@@QAE@IH@Z cannot be right as a declared name
// because it is the mangled symbol of GThread::GThread(unsigned int, int): the
// bytes agree and the name is the constructor, so this looks like a checker gap
// (a mangled library name vs a C++ ctor name) rather than a library error;
// please confirm. Tried: new (this) GThread(...) gave an EH frame and a null
// check (score 80, then 21); throw() on the ctor removed the EH frame; a
// class-specific placement operator new did not remove the null check;
// this->GThread::GThread(...) gives the exact bytes. The closure's own name is
// a placeholder (__dtor_closure_placeholder); the checker did not flag it.
// PROPOSE: none.

class GThread
{
  public:
    GThread(unsigned int flags, int id) throw();
    static __forceinline void *operator new(size_t, void *p)
    {
        return p;
    }
    void __dtor_closure_placeholder();
};

class GMatrix2D
{
  public:
    float M[2][3];
    void Swap(GMatrix2D *other);
};

// From src/ThirdParty_Scaleform/0x00401D50_GEvent_defaultconstructorclosure.cpp
// FUNCTION: 0x00401D50
void GEvent::DefaultConstructorClosure()
{
    this->GEvent::GEvent(false, false);
}

// From
// src/ThirdParty_Scaleform/0x00401D70_GThread_defaultconstructorclosure.cpp
// FUNCTION: 0x00401D70
void GThread::__dtor_closure_placeholder()
{
    this->GThread::GThread(0x20000, -1);
}

// From src/ThirdParty_Scaleform/0x00402AB0_GMatrix2D_Swap.cpp
// FUNCTION: 0x00402AB0
void GMatrix2D::Swap(GMatrix2D *other)
{
    float first = M[0][0];
    M[0][0] = other->M[0][0];
    other->M[0][0] = first;
    {
        float t = M[0][1];
        M[0][1] = other->M[0][1];
        other->M[0][1] = t;
    }
    {
        float t = M[0][2];
        M[0][2] = other->M[0][2];
        other->M[0][2] = t;
    }
    {
        float t = M[1][0];
        M[1][0] = other->M[1][0];
        other->M[1][0] = t;
    }
    {
        float t = M[1][1];
        M[1][1] = other->M[1][1];
        other->M[1][1] = t;
    }
    {
        float t = M[1][2];
        M[1][2] = other->M[1][2];
        other->M[1][2] = t;
    }
}
