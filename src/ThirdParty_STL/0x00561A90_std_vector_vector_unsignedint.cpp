// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): Score 4; 0 bytes differ, including EH helper. Real VC8 vector base default constructor plus ECBase::ECDynArray count wrapper (packet merged class evidence) and resize by value reproduces all 119 bytes. Element is 36 bytes: int, two bools, wstring at +8; inline zero initialization. Explicit specialization declarations keep real wstring default ctor and vector resize out of line. Original std::vector count ctor calls _Construct_n and scored 96. A named wstring stand-in conflicts with the real vector header typedef and cannot be used truthfully. NAME: 0x004C0D90 std::wstring::wstring cannot be right because VC8 defines std::wstring as typedef basic_string<wchar_t,char_traits<wchar_t>,allocator<wchar_t> >; its real constructor symbol is std::basic_string<>::basic_string. Checker rejects this typedef-equivalent name despite 0 byte differences. Budget ended early under AGENTS.md zero-byte NAME rule.
#include <vector>
#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::basic_string(); }
struct Elem { int a; bool b, c; std::wstring text; Elem() : a(0), b(false), c(false) {} };
namespace std { template<> void vector<Elem>::resize(unsigned int, Elem); }
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public: ECDynArray(unsigned int n);
};
// FUNCTION: 0x00561A90 ECBase::ECDynArray<Elem>::ECDynArray
template<> ECDynArray<Elem>::ECDynArray(unsigned int n) { if (n > 0) resize(n, Elem()); }
}
