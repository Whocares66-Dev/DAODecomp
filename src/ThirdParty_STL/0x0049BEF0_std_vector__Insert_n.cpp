// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; reference at +0x159. NAME: 0x0049B980 std::_Uninitialized_fill_n<Offer*,unsigned int,Offer,std::allocator<Offer>> cannot be right because the actual VC8 vector header emits std::vector<Offer>::_Ufill at that address; the existing matched file 0x0049B980 instantiates vector::_Ufill. Using the real Offer layout with std::wstring members produced identical bytes.
#include <vector>
#include <string>
struct Offer {
    std::wstring unk00, unk1C, unk38;
    int unk54;
    std::wstring unk58, unk74, unk90, unkAC, unkC8, unkE4, unk100, unk11C, unk138, unk154;
    unsigned char unk170, unk171, unk172, unk173;
    Offer();
    Offer(const Offer&);
    ~Offer();
    Offer& operator=(const Offer&);
    bool operator==(const Offer& o) const { return unk54 == o.unk54; }
    bool operator<(const Offer& o) const { return unk54 < o.unk54; }
};
// FUNCTION: 0x0049BEF0 std::vector<Offer>::_Insert_n
template class std::vector<Offer>;
