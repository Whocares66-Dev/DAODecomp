#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
struct RefObj {
    int pad0[3];
    int refs;
    void FUN_009802B0();
};

#pragma pack(push, 4)
struct GASValue {
    unsigned char type;
    union {
        double number;
        RefObj* obj;
    };
    int unkC;

    void FUN_00983360();
    void FUN_00983480(const GASValue*);
    GASValue* FUN_00983FA0(GASValue*, GASEnvironment*, int);
    double FUN_00983A20(GASEnvironment*);
    void FUN_00983E30(GASEnvironment*, int);
    void FUN_00983F30(GASEnvironment*, RefObj**);
    RefObj** FUN_009839C0(RefObj**, GASEnvironment*, int);
    RefObj** FUN_00983980(RefObj**, GASEnvironment*, int) const;
    void FUN_009842C0(GASEnvironment*, GASValue*);
};
#pragma pack(pop)

// Adds two values as numbers, or concatenates them if either converts to a string.
// FUNCTION: 0x009842C0
void GASValue::FUN_009842C0(GASEnvironment* env, GASValue* other) {
    GASValue left, right;
    left.type = 0;
    right.type = 0;

    {
        GASValue tmp;
        left.FUN_00983480(FUN_00983FA0(&tmp, env, 0));
        if (tmp.type >= 5)
            tmp.FUN_00983360();
    }
    {
        GASValue tmp;
        right.FUN_00983480(other->FUN_00983FA0(&tmp, env, 0));
        if (tmp.type >= 5)
            tmp.FUN_00983360();
    }

    if (left.type != 5 && right.type != 5) {
        double sum = right.FUN_00983A20(env);
        sum += left.FUN_00983A20(env);
        if (type >= 5)
            FUN_00983360();
        type = 3;
        number = sum;
    } else {
        int mode = *reinterpret_cast<unsigned char*>(const_cast<char*>(&env->unk7c));
        left.FUN_00983E30(env, mode);

        RefObj* temporary;
        left.FUN_00983F30(env, right.FUN_009839C0(&temporary, env, mode));
        {
            RefObj* ref = temporary;
            if (--ref->refs == 0)
                ref->FUN_009802B0();
        }

        RefObj** stringValue = left.FUN_00983980(&temporary, env, -1);
        if (type >= 5)
            FUN_00983360();
        type = 5;
        obj = *stringValue;
        ++obj->refs;

        RefObj* ref = temporary;
        if (--ref->refs == 0)
            ref->FUN_009802B0();
    }

    if (right.type >= 5)
        right.FUN_00983360();
    if (left.type >= 5)
        left.FUN_00983360();
}
