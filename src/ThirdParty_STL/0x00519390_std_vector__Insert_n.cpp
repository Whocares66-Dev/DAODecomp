// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; NAME: 0x005191A0 std::uninitialized_fill_n<GFxValue*,unsigned int,GFxValue> cannot be right because the real VC8 vector implementation emits std::vector<GFxValue>::_Ufill as a thiscall member (ecx is the vector and ret 0xc), and this same address was previously matched as vector<Math::Vector4f>::_Ufill. A free std::uninitialized_fill_n cannot truthfully have that member calling convention.
#include <vector>
struct GFxValue {
    int a, b; struct D { int c, d; } data;
    GFxValue() {}
    GFxValue(const GFxValue& o) : a(o.a), data(o.data) {}
    GFxValue& operator=(const GFxValue& o) { a = o.a; data = o.data; return *this; }
};
// FUNCTION: 0x00519390 std::vector<GFxValue>::_Insert_n
template class std::vector<GFxValue>;
