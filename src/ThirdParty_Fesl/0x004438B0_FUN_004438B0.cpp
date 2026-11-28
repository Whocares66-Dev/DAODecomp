#include "Fesl/Allocator.h"
extern int PTR_FUN_00AE5858;
struct TagField
{
    bool IsDwordSet_0x20();
    unsigned GetDword_0x20();
};
struct UserInfo
{
    int name[16];
    int unk40[4];
    __int64 unk50, unk58, unk60;
};
struct Result
{
    unsigned count;
    TagField *field;
    Result *FUN_00421D00(TagField *);
};
struct FeslObject
{
    void FUN_00420B10(int, int);
};
unsigned char *__fastcall FUN_0041CC90(unsigned char *);
int __fastcall FUN_00443630(void *, __int64, __int64);
struct FeslNode
{
    virtual void f0();
    virtual unsigned char *f1();
    FeslNode *next;
};
struct FeslList
{
    char pad[0x14];
    FeslNode *head;
    void FUN_004425C0(unsigned char *, char);
};
struct FeslState
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual FeslObject *f6(__int64);
    FeslObject *FUN_00443630(void *, __int64, UserInfo *);
    bool FUN_00425C60(unsigned, UserInfo *);
    char pad[0xfc];
    FeslList list;
    void FUN_004438B0(TagField *, int);
};
// Reads user information and dispatches the corresponding callback.
// FUNCTION: 0x004438B0
void FeslState::FUN_004438B0(TagField *field, int unused)
{
    Result result;
    result.FUN_00421D00(field);
    unsigned count = result.count;
    FeslObject **objects = 0;
    unsigned used = 0;
    if (!field->IsDwordSet_0x20() && count > 0)
    {
        objects = (FeslObject **)Fesl::Allocator::GetInstance()->vf07_Allocate(count * 4, 2);
        for (unsigned i = 0; i < count; ++i)
        {
            UserInfo info;
            FUN_0041CC90((unsigned char *)&info);
            if (((FeslState *)&result)->FUN_00425C60(i, &info))
            {
                FeslObject *object = f6(info.unk50);
                if (!object)
                {
                    struct
                    {
                        void *vtable;
                        int pad;
                        int a, b, c, d;
                    } context;
                    context.a = 0;
                    context.b = 0;
                    context.d = 0;
                    context.vtable = &PTR_FUN_00AE5858;
                    context.c = 7;
                    object = FUN_00443630(&context, info.unk50, &info);
                    object->FUN_00420B10(*(int *)&info.unk58, *((int *)&info.unk58 + 1));
                }
                if (object)
                    objects[used++] = object;
            }
        }
    }
    FeslNode *node = list.head;
    unsigned id = *((unsigned *)field + 9);
    while (node)
    {
        unsigned char *p = node->f1();
        if (*(unsigned *)(p + 0x18) == id)
        {
            p = node->f1();
            if (p)
            {
                if (*(int *)p || *(int *)(p + 8))
                {
                    unsigned value = field->GetDword_0x20();
                    if (*(int *)p)
                        ((void(__cdecl *)(void *, unsigned, void *, unsigned)) * (int *)p)(p, value, objects, used);
                    else if (*(int *)(p + 8))
                        ((void(__cdecl *)(unsigned, void *, unsigned)) * (int *)(p + 8))(value, objects, used);
                }
                list.FUN_004425C0(p, 1);
            }
            break;
        }
        node = node->next;
    }
    if (objects)
        Fesl::Allocator::GetInstance()->vf08_Free(objects, 2);
}
