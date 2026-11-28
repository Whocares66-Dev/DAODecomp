// best attempt, score 8 (0 = match), GPT-6.1 Sol (Codex): Score 8: all 285
// function bytes and generated EH code match; only 2 erroneous name checks
// remain. Initial index n ^ temp.unk8 after temp.unk8=n retains cmp ebx,edi and
// jbe; volatile unk18 store fixes final lea scheduling. Explored loop helpers,
// ctor body, nested array/swap, signed index, zero derivations, barriers,
// direct destructor, and const input. Class confirmed OC3Ent::Face::FxAnimCurve
// by caller 0x00A0D330 and destructor 0x00A16F50. CHECKER: tools/daodb.py
// names_agree line 283 extracts embedded FUN_00A16FB0 from compiler-generated
// __ehhandler and __ehfuncinfo symbols, then rejects their actual addresses
// 0x00AC953F and 0x00BE4C18 before reaching the unnamed-address allowance at
// line 289; both address-library names are empty. No truthful C++ rename can
// fix this while retaining FUN_00A16FB0. Preserve this byte-exact candidate and
// fix the checker.
#include <new>
struct VecLike
{
    float x, y, z, w;
    int unk10;
    VecLike *FUN_00A1C590(float, float, float, float);
    __forceinline VecLike(float a, float b, float c, float d)
    {
        FUN_00A1C590(a, b, c, d);
    }
};
struct FUN_00A16800_Class
{
    VecLike *data;
    unsigned count;
    unsigned unk8;
    FUN_00A16800_Class(int);
    void FUN_00A16C50();
    __forceinline ~FUN_00A16800_Class()
    {
        FUN_00A16C50();
    }
};
template <class T> __forceinline void exchange(T &a, T &b)
{
    T t = a;
    a = b;
    b = t;
}
namespace OC3Ent
{
namespace Face
{
struct FxAnimCurve
{
    int pad0[3];
    VecLike *data;
    unsigned count;
    unsigned unk14;
    int unk18;
    void FUN_00A16FB0(float *values, unsigned n);
};
} // namespace Face
} // namespace OC3Ent
// Rebuilds the animation curve keys from serialized groups of four floats.
// The caller is OC3Ent::Face::FxAnim::vfunction4 (0x00A0D330).
// FUNCTION: 0x00A16FB0
void OC3Ent::Face::FxAnimCurve::FUN_00A16FB0(float *values, unsigned n)
{
    if (values && n > 0)
    {
        FUN_00A16800_Class temp(n);
        temp.unk8 = n;
        // Keep the original initial range check after the length assignment.
        unsigned i = n ^ temp.unk8;
        if (n > i)
            do
            {
                float a = *values++;
                float b = *values++;
                float c = *values++;
                float d = *values++;
                new (&temp.data[i]) VecLike(a, b, c, d);
            } while (++i < n);
        exchange(data, temp.data);
        exchange(count, temp.count);
        unsigned old = unk14;
        unk14 = n;
        temp.unk8 = old;
        (volatile int &)unk18 = -1;
    }
}
