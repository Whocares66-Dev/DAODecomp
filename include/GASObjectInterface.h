#pragma once
#include <new>
struct GASEnvironment;
class TextRef;
class RefObj;
struct GASValue {
    unsigned char type;
    int data0, data1, data2;
    GASValue* FUN_00983020(GASValue*, unsigned int);
    void FUN_00983360();
    void FUN_00980BA0(void*, unsigned char);
    int* FUN_00983980(int*, GASEnvironment*, int) const;
    TextRef* FUN_00983980(TextRef*, GASEnvironment*, int) const;
    RefObj** FUN_00983980(RefObj**, GASEnvironment*, int) const;
};
struct GASEnvironment { char* unk0; };
class GASObjectInterface {
public:
    struct MemberVisitor {
        virtual ~MemberVisitor();
        virtual void Visit(TextRef*, GASValue*, int) = 0;
    };

    GASObjectInterface();
    virtual ~GASObjectInterface();
    virtual void vf1(); virtual void vf2(); virtual void vf3() = 0;
    virtual void vf4() = 0; virtual void vf5() = 0; virtual void vf6() = 0; virtual void vf7() = 0;
    virtual void vf8() = 0; virtual void vf9() = 0; virtual void vf10() = 0; virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual bool vf13(GASEnvironment*, char*, GASValue*) = 0;

    virtual void* vfunction15(void* param_1);
    virtual void vf15() = 0;
    virtual GASValue* FUN_009203E0(GASValue*, GASEnvironment*); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22();
    GASObjectInterface* ScalarDeletingDtor(unsigned flags);
    struct Data {
        int unk0, unk4;
        struct VTable {
            void* unk0;
            void (__fastcall *release)(Data*, int);
        } *unk8;
    } *unk4;
};

