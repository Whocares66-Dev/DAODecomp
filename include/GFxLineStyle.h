#pragma once
#include <new>

struct GFxLineStyleData {
    int unk0;
    int unk4;
    int unk8;
    void FUN_009CEB60();
};
struct Value { int unk0; __forceinline Value() {} __forceinline Value(const Value& other) : unk0(other.unk0) {} };
class GFxLineStyle {
public:
    GFxLineStyle();
    GFxLineStyle(int);
    virtual ~GFxLineStyle();
    virtual void FUN_009CEFC0(int* target);
    void FUN_009CFA20(int);
    GFxLineStyle* ScalarDeletingDtor(unsigned flags);
    unsigned short unk4;
    unsigned char pad6[2];
    Value unk8;
    GFxLineStyleData* data;
    unsigned short unk10;
    unsigned char pad12[2];
    float unk14;
};


