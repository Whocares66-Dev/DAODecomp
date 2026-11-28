#pragma once
#include <new>
struct GASEnvironment;
struct GASObject;
class GASFunctionRef;
class GASString;
class GASStringContext;
class GASMember;
class GASPropFlags;
class TextRef;
class RefObj;
struct GASValue
{
    unsigned char type;
    int data0, data1, data2;

    GASValue()
    {
    }
    GASValue(GASObject *) throw();            // 0x00982B90
    GASValue(const GASFunctionRef &) throw(); // 0x00982C80

    GASValue *FUN_00983020(GASValue *, unsigned int);
    void FUN_00983360();
    void FUN_00980BA0(void *, unsigned char);
    int *FUN_00983980(int *, GASEnvironment *, int) const;
    TextRef *FUN_00983980(TextRef *, GASEnvironment *, int) const;
    RefObj **FUN_00983980(RefObj **, GASEnvironment *, int) const;
};
class GASObjectInterface
{
  public:
    struct MemberVisitor;

    GASObjectInterface();
    virtual ~GASObjectInterface();
    virtual void vf1();
    virtual void vf2();
    // VC8 emits each pair of virtual overloads in reverse declaration order.
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &) = 0;
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &) = 0;
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *) = 0;
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *) = 0;
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *) = 0;
    virtual bool DeleteMember(GASStringContext *, const GASString &) = 0;
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char) = 0;
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const = 0;
    virtual bool HasMember(GASStringContext *, const GASString &, bool) = 0;
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &) = 0;
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *) = 0;

    virtual void *vfunction15(void *param_1);
    virtual void vf15() = 0;
    virtual GASValue *FUN_009203E0(GASValue *, GASEnvironment *);
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    GASObjectInterface *ScalarDeletingDtor(unsigned flags);
    struct Data
    {
        int unk0, unk4;
        struct VTable
        {
            void *unk0;
            void(__fastcall *release)(Data *, int);
        } *unk8;
    } *unk4;
};
