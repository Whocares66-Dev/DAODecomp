// best attempt, score 4 (0 = match), agy:gemini-4-hydrogen: NAME: 0x00541320 std::_Uninit_fill_n<?*,unsigned int,?> cannot be right because 0x00541620 (std::vector<Elem32>::_Insert_n) matches 429/429 bytes (0 bytes differ, score 4) using VC8 <vector>, which calls std::vector<T>::_Ufill (thiscall, ecx=this, ret 0xc) at 0x00541320; 0x00541320 is already matched as std::vector<Physics::Contact>::_Ufill in src/ThirdParty_STL/0x00541320_std__Uninit_fill_n.cpp.
#include <vector>
#include <memory>

struct Inner {
    float b;
    unsigned c, d;
    Inner() {}
    Inner(const Inner& x) {
        b = x.b;
        const unsigned* q = &x.c;
        unsigned* p = &c;
        p[0] = q[0];
        p[1] = q[1];
    }
};

struct Elem32 {
    float a;
    Inner inner;
    unsigned e, f;
    float g, h;
    ~Elem32() {}
};

// FUNCTION: 0x00541620 std::vector<Elem32>::_Insert_n
template class std::vector<Elem32>;
