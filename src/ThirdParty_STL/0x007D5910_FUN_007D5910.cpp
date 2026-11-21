// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero byte differences; NAME: 0x00847C40 std::_Uninit_fill_n<Elem24 *,unsigned int,Elem24> cannot be right because VC8 vector::_Insert_n calls the thiscall member std::vector<Elem24>::_Ufill at this address, and the already matched source 0x00847C40 instantiates that member. A 24-byte char array element matches all bytes.
#include <vector>
struct Elem24 { char a[24]; bool operator==(const Elem24& o) const { return a[0] == o.a[0]; } bool operator<(const Elem24& o) const { return a[0] < o.a[0]; } };
// Inserts repeated elements into the vector.
// FUNCTION: 0x007D5910 std::vector<Elem24>::_Insert_n
template class std::vector<Elem24>;
