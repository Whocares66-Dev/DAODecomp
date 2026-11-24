#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
// best attempt, score 4 (0 = match), Claude Sonnet 5.5: NAME: 0x004C2510 std::wstring::wstring_copy cannot be right as a plain member name: 0 bytes differ with `std::wstring GetEndScript(){ return endScript; }` and a copy constructor `wstring(const wstring&)` (return-by-value gives the push ecx / mov [esp+8],0 NRVO flag). The checker only complains that the callee is named wstring::wstring, not wstring_copy; the library name should be the copy constructor std::wstring::wstring.


class CutscenePlayer {
public:
    int pad0[0xcc / 4];
    std::wstring endScript;
    std::wstring GetEndScript();
};

// FUNCTION: 0x00691CF0
std::wstring CutscenePlayer::GetEndScript()
{
    return endScript;
}
