#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
class GDelegatedFile {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(int, int, int);
    int unk4, unk8, unkC;
    GDelegatedFile* unk10;
    void FUN_0041B9F0(int, int, int);
};
// Forwards a three-argument virtual call to the wrapped file.
// FUNCTION: 0x0041B9F0
void GDelegatedFile::FUN_0041B9F0(int a, int b, int c) {
    unk10->v15(a, b, c);
    _ReadWriteBarrier();
}

