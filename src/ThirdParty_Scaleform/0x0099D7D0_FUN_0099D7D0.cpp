#include <stdlib.h>
#include <intrin.h>
struct KeyNode
{
    int unk0, unk4;
    KeyNode *folded;
    int refs;
    unsigned hash;
};
struct Key
{
    KeyNode *node;
};
struct FUN_00980C80_owner;
struct Value
{
    unsigned char type, flags;
    unsigned short pad;
    int a, b, c;
    void FUN_00982A50(const Value *);
    void FUN_00983360();
    void FUN_00983480(const Value *);
    int FUN_00983120(void *);
    FUN_00980C80_owner *FUN_00983020(FUN_00980C80_owner *, void *);
};
Value *__fastcall FUN_00982A50(Value *, void *, const Value *);
void __fastcall FUN_00983480(Value *, void *, const Value *);
void __fastcall FUN_009808A0(int *);
void __fastcall FUN_00980BF0(void *);
struct FUN_00980C80_owner
{
    void *unk0;
    void *unk4;
    unsigned char unk8;
    void FUN_00980E50(const FUN_00980C80_owner &);
};
struct Frame;
struct Object
{
    void FUN_00984C40(Frame *, void *, Value *);
};
struct Entry
{
    Value value;
    int rest[2];
};
struct Table
{
    int unk;
    unsigned mask;
    int pad[2];
    Entry entries[1];
};
struct HashSet;
struct FindResult
{
    HashSet *table;
    unsigned index;
    __forceinline bool IsValid() const;
};
struct HashSet
{
    Table *table;
    FindResult FUN_00938E40(Key *, bool);
};
__forceinline bool present(HashSet *table)
{
    if (!table || !table->table)
        return false;
    _ReadWriteBarrier();
    return true;
}
struct Node
{
    char pad[0x14];
    Node *next;
    HashSet set;
    char pad20[0x10];
    char active;
};
struct Frame
{
    char pad[0x78];
    KeyNode **strings;
    unsigned char version;
};
struct Receiver;
bool __fastcall FUN_0099D3C0(Receiver *, void *, Frame *, void *, Value *, Value *);
struct Env
{
    void *vt;
    int pad;
    void **refvt;
    char padding[0x60];
};
struct Receiver
{
    bool FUN_0099D3C0(Frame *, Key *, Value *, Value *);
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual Env *getEnv();
};
struct GASObject
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual bool set(void *, Key *, Value *, unsigned char *);
    virtual void f13();
    virtual void f14();
    virtual void setSpecial(void *, int);
    Node *parent;
    HashSet setTable;
    FUN_00980C80_owner owner;
    int watch;
    unsigned char dirty;
    bool FUN_0099D7D0(Frame *, Key *, Value &, unsigned char *);
};
__forceinline void *GetObjectHolder(Receiver *receiver)
{
    return receiver ? (char *)receiver + 16 : 0;
}
extern int DAT_00C3FB94;
extern Value DAT_00C3FB84;
void __cdecl FUN_00AD90E0();
// Sets an object's property, invoking inherited setters and special property
// handling.
// FUNCTION: 0x0099D7D0
bool GASObject::FUN_0099D7D0(Frame *frame, Key *key, Value &inputValue, unsigned char *attributes)
{
    if (!(DAT_00C3FB94 & 1))
    {
        DAT_00C3FB94 |= 1;
        DAT_00C3FB84.type = 10;
        atexit(FUN_00AD90E0);
    }
    unsigned char attr = 0;
    FindResult found = setTable.FUN_00938E40(key, frame->version > 6);
    HashSet *own = found.table;
    if (!(present(own) && found.index <= own->table->mask))
    {
        for (Node *n = parent; n; n = n->next)
        {
            if (n->active)
            {
                FindResult other = n->set.FUN_00938E40(key, frame->version > 6);
                HashSet *inherited = other.table;
                if (present(inherited) && other.index <= inherited->table->mask)
                {
                    if (inherited->table->entries[other.index].value.type == 9)
                    {
                        found.table = inherited;
                        found.index = other.index;
                    }
                    own = found.table;
                    break;
                }
                own = found.table;
            }
        }
    }
    Value *property;
    if (present(own) && found.index <= own->table->mask)
    {
        property = &own->table->entries[found.index].value;
        attr = property->flags;
        if (attr & 4)
            return false;
        if (property->type == 9)
        {
            Value copy;
            copy.FUN_00982A50(property);
            Receiver *receiver = (Receiver *)((char *)this - 16);
            Env *env = receiver->getEnv();
            void *holder;
            if (env)
            {
                ((void(__thiscall *)(Env *))env->refvt[0])(env);
                holder = (char *)env + 0x6c;
            }
            else
                holder = ((unsigned)this - 16) ? (void *)this : 0;
            ((Object *)&copy)->FUN_00984C40(frame, holder, &inputValue);
            if (env)
                ((void(__fastcall *)(Env *, int))env->refvt[1])(env, 0);
            if (copy.type >= 5)
                copy.FUN_00983360();
            return true;
        }
    }
    else
    {
        attr = *attributes;
        property = 0;
    }
    Value *originalValue = &inputValue;
    Value result;
    result.type = 0;
    Value *value = &inputValue;
    if (watch && ((Receiver *)((char *)this - 16))->FUN_0099D3C0(frame, key, value, &result))
        value = &result;
    if (!property)
    {
        bool ok = set(&frame->strings, key, value, &attr);
        if (result.type >= 5)
            result.FUN_00983360();
        return ok;
    }
    if (originalValue->type == 9)
        dirty = 1;
    if (frame->version > 6)
    {
        KeyNode *k = key->node;
        if (k == frame->strings[0x120 / 4])
        {
            if (originalValue->type != 10)
                setSpecial(&frame->strings, originalValue->FUN_00983120(frame));
            value = &DAT_00C3FB84;
        }
        else if (k == frame->strings[0x130 / 4])
        {
            if (originalValue->type != 10)
            {
                FUN_00980C80_owner temp;
                FUN_00980C80_owner *v = originalValue->FUN_00983020(&temp, frame);
                owner.FUN_00980E50(*v);
                FUN_00980BF0(&temp);
            }
            value = &DAT_00C3FB84;
        }
        else
            goto normalProperty;
    }
    else
    {
        if (!key->node->folded)
            FUN_009808A0((int *)key->node);
        if (frame->strings[0x120 / 4]->folded == key->node->folded)
        {
            if (originalValue->type != 10)
                setSpecial(&frame->strings, originalValue->FUN_00983120(frame));
            value = &DAT_00C3FB84;
        }
        else if (frame->strings[0x130 / 4]->folded == key->node->folded)
        {
            if (originalValue->type != 10)
            {
                FUN_00980C80_owner temp;
                FUN_00980C80_owner *v = originalValue->FUN_00983020(&temp, frame);
                owner.FUN_00980E50(*v);
                FUN_00980BF0(&temp);
            }
            value = &DAT_00C3FB84;
        }
        else
            goto normalProperty;
    }

normalProperty:
    property->FUN_00983480(value);
    if (result.type >= 5)
        result.FUN_00983360();
    return true;
}
