#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct GFxButtonCharacter;
struct ScaleformTable
{
};
struct ScaleformObject;
struct Value
{
    unsigned char type;
    int data[3];
    void FUN_00983360();
};
struct RefObj
{
    char pad[12];
    int refs;
    char pad10[4];
    unsigned count;
    void FUN_009802B0();
    __forceinline void Release()
    {
        if (--refs == 0)
            FUN_009802B0();
    }
};
struct ScaleformObject : RefObj
{
};

namespace GMemory
{
void __stdcall Free(void *);
}
struct FUN_0097B320_t
{
    int refs;
    void ReleasePair();
};
struct Result
{
    int refs;
};

struct Event
{
    unsigned type;
    unsigned unk4;
    unsigned short key;
    unsigned char unkA, unkB;
    unsigned unkC;
    ScaleformObject **FUN_00930FB0(ScaleformObject **, ScaleformTable *);
    __forceinline Event &operator=(const Event &e)
    {
        type = e.type;
        unk4 = e.unk4;
        *(unsigned *)&key = *(const unsigned *)&e.key;
        unkC = e.unkC;
        return *this;
    }
};
struct Resource;
struct Release
{
    void *v0;
    void(__fastcall *v1)(Resource *, int);
};
struct Resource
{
    int a, b;
    Release *release;
};
struct Action
{
    int unk0, type;
    Result *result;
    Resource *unkC;
    Event event;
};
struct GFxMovieRoot
{
    Action *InsertEmptyAction(int);
};
struct Node
{
};
struct Holder
{
    bool Check(Node *);
};
struct Movie
{
    bool Check(Node *);
    char pad[0xa14];
    GFxMovieRoot root;
    char pad2[0x9b];
    char unkAB4;
    bool FUN_00966FA0(int);
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual float v30(float, int);
};
struct Context
{
    char pad[0x78];
    ScaleformTable table;
    char pad79[3];
    unsigned char version;
};
struct Interface
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual bool v13(ScaleformTable *, ScaleformObject **, Value *);
};
struct Handler
{
    void(__fastcall *down)(GFxButtonCharacter *);
    void(__fastcall *up)(GFxButtonCharacter *, int);
};
struct GFxASCharacter : Node
{
    Result *FUN_0097DC20();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual Movie *v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual Context *v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual bool v56(Event *);
};
struct GFxButtonCharacter : GFxASCharacter
{
    char pad4[4];
    Handler *handler;
    char padC[0x60];
    Interface interface;
    bool FUN_009712E0(Event *, unsigned *);
};
// Dispatches button key events and queues the associated action.
// FUNCTION: 0x009712E0
bool GFxButtonCharacter::FUN_009712E0(Event *event, unsigned *flags)
{
    Context *context = v23();
    ScaleformTable *table = &context->table;
    ScaleformObject *object;
    event->FUN_00930FB0(&object, table);
    if (object->count > 0)
    {
        Value value;
        value.type = 0;
        if (event->type == 0x40 || event->type == 0x80)
        {
            if (interface.v13(table, &object, &value) && context->version >= 6 && v16()->FUN_00966FA0((int)this))
            {
                Movie *movie = v16();
                Action *action = movie->root.InsertEmptyAction(4);
                if (action)
                {
                    Event copy = *event;
                    action->type = 2;
                    Result *result = FUN_0097DC20();
                    if (result)
                        ++result->refs;
                    FUN_0097B320_t *old = (FUN_0097B320_t *)action->result;
                    if (old && --old->refs <= 0)
                    {
                        old->ReleasePair();
                        GMemory::Free(old);
                    }
                    action->result = result;
                    _ReadWriteBarrier();
                    if (action->unkC)
                        action->unkC->release->v1(action->unkC, 0);
                    action->unkC = 0;
                    action->event = copy;
                }
            }
            if (value.type >= 5)
                value.FUN_00983360();
        }
    }
    if (event->type == 0x40)
    {
        if (!(*flags & 1))
        {
            Event e;
            e.type = 0x20000;
            e.unk4 = 0;
            e.key = event->key;
            e.unkA = event->unkA;
            e.unkB = 0;
            ((char *)&e)[12] = 0;
            ((char *)&e)[13] = 0;
            if (v56(&e))
                *flags |= 1;
        }
        Movie *movie = v16();
        if (movie->Check(reinterpret_cast<Node *>(this)) && movie->unkAB4 && (event->key == 13 || event->key == 32))
        {
            Event e;
            e.type = 0x400;
            e.unk4 = 0;
            e.key = 0;
            e.unkA = 0;
            e.unkB = 0xff;
            ((char *)&e)[12] = 0;
            ((char *)&e)[13] = 0;
            v56(&e);
            handler->down(this);
            v16()->v30(0.0f, 0);
            e.type = 0x800;
            e.unk4 = 0;
            e.key = 0;
            e.unkA = 0;
            e.unkB = 0xff;
            ((char *)&e)[12] = 0;
            ((char *)&e)[13] = 0;
            v56(&e);
            handler->up(this, 0);
        }
    }
    object->Release();
    return true;
}
