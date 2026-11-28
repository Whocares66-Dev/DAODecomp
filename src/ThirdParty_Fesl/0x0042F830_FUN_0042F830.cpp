#include <intrin.h>
#include <stdlib.h>
extern "C" int __cdecl printf(const char *, ...);
struct Node;
struct Allocator
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void deallocate(void *, int);
};
extern Allocator *DAT_00c1d9e0;
struct LoggerVtable
{
    void *pad[5];
    void(__cdecl *log)(void *, int, const char *, ...);
};
struct Logger
{
    LoggerVtable *vtable;
};
extern Logger *DAT_00c1d9e8;
class Unnamed_0042E5A0
{
  public:
    char pad[0xc];
    Node *unkC;
    void FUN_0042E5A0(Node *);
    ~Unnamed_0042E5A0() throw()
    {
        FUN_0042E5A0(unkC);
    }
};
struct FeslBase
{
    virtual ~FeslBase() throw()
    {
    }
};
struct FeslMember
{
    virtual ~FeslMember() throw()
    {
        __assume(this != 0);
    }
    char pad[0x10];
};
struct FeslStorage
{
    FeslMember member;
    char pad14[8];
    void *unk1C;
    char pad20[0x280];
    ~FeslStorage() throw()
    {
        void *p = *(void **)((char *)this + 0xc);
        if (p && p != unk1C)
        {
            if (!DAT_00c1d9e0)
                printf("no FESL allocator defined\n");
            if (DAT_00c1d9e0)
                DAT_00c1d9e0->deallocate(p, 0);
            else
                free(p);
        }
    }
};
struct FeslObject : FeslBase
{
    char pad4[0x68];
    int services[19];
    int managers[9];
    char padDC[8];
    FeslMember a;
    FeslStorage b;
    Unnamed_0042E5A0 map;
    virtual ~FeslObject() throw();
};
// Reports uncleaned services and managers and releases owned storage.
// FUNCTION: 0x0042F830
FeslObject::~FeslObject() throw()
{
    for (int i = 0; i < 19; ++i)
        if (services[i])
            DAT_00c1d9e8->vtable->log(DAT_00c1d9e8, 0x100, "Error: Service #%i not cleaned up properly!!\n", i);
    for (int j = 0; j < 9; ++j)
        if (managers[j])
            DAT_00c1d9e8->vtable->log(DAT_00c1d9e8, 0x100, "Error: Manager #%i not cleaned up properly!!\n", j);
}
