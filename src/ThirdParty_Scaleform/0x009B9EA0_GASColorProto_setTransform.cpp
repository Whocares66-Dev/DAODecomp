#include "GRefCountBaseImpl.h"
#include "GASObjectInterface.h"
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct Object;
struct Q;
struct QTable {
    void (__thiscall *addref)(Q*);
    void (__fastcall *release)(Q*, int);
};
struct Transform {
    float v[8];
};
struct Q {
    void FUN_0096EBB0(const Transform&);
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void update(int);
    int unk4;
    QTable* table;
    char padC[0x1c];
    Transform transform;
};
struct RefHolder {
    int* block;
    Q* obj;
    __declspec(noalias) Q** FUN_00980F50(Q**);
};

#pragma pack(push, 4)
struct Value {
    unsigned char type;
    unsigned char p1, p2, p3;
    double number;
    int extra;
    void FUN_00983360();
    double FUN_00983A20(void*);
    Object* FUN_00983240(void*);
};
#pragma pack(pop)

struct Object {
    bool FUN_00920370(void*, const char*, Value*);
};

struct FUN_00982E40 {
    void Run(int, int, int);
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {
public:
    int pad1C[5];
};
class GASColorObject : public GASObject {};

struct Args {
    int unk0;
    Value* result;
    GASObjectInterface* object;
    int padC[3];
    char* env;
    int count;
    bool FUN_00982E20(int);
    Value* FUN_00983430(unsigned);
};

class GASColorProto {
public:
    static void setTransform(Args*);
};

// FUNCTION: 0x009B9EA0
void GASColorProto::setTransform(Args* args) {
    if (!args->FUN_00982E20(0x15)) {
        ((FUN_00982E40*)args)->Run((int)"Color", 0, 0);
        return;
    }
    GASColorObject* obj = static_cast<GASColorObject*>(args->object);
    if (obj) {
        Q* q;
        {
            Q* volatile temp;
            ((RefHolder*)((char*)obj + 0x30))->FUN_00980F50((Q**)&temp);
            q = temp;
        }
        if (q) {
            q->table->addref(q);
            q->table->release(q, 0);
        }
        if (args->count >= 1 && q) {
            Object* target = args->FUN_00983430(0)->FUN_00983240(args->env);
            if (target == 0) { q->table->release(q, 0); _ReadWriteBarrier(); return; }
            {
                Transform t = q->transform;
                void* env = args->env + 0x78;
                Value v;
                v.type = 0;
                if (target->FUN_00920370(env, "ba", &v)) {
                    t.v[4] = (float)v.FUN_00983A20(args->env) / 100.0;
                }
                if (target->FUN_00920370(env, "ga", &v)) {
                    t.v[2] = (float)v.FUN_00983A20(args->env) / 100.0;
                }
                if (target->FUN_00920370(env, "ra", &v)) {
                    t.v[0] = (float)v.FUN_00983A20(args->env) / 100.0;
                }
                if (target->FUN_00920370(env, "aa", &v)) {
                    t.v[6] = (float)v.FUN_00983A20(args->env) / 100.0;
                }
                if (target->FUN_00920370(env, "bb", &v)) {
                    t.v[5] = (float)v.FUN_00983A20(args->env);
                }
                if (target->FUN_00920370(env, "gb", &v)) {
                    t.v[3] = (float)v.FUN_00983A20(args->env);
                }
                if (target->FUN_00920370(env, "rb", &v)) {
                    t.v[1] = (float)v.FUN_00983A20(args->env);
                }
                if (target->FUN_00920370(env, "ab", &v)) {
                    t.v[7] = (float)v.FUN_00983A20(args->env);
                }
                q->FUN_0096EBB0(t);
                q->update(0);
                if (v.type >= 5) {
                    v.FUN_00983360();
                }
            }
            q->table->release(q, 0);
            _ReadWriteBarrier();
            return;
        }
        if (q) {
            q->table->release(q, 0);
            _ReadWriteBarrier();
        }
    }
}
