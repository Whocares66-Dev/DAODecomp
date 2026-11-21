// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x004C2510 std::wstring::wstring(const std::wstring&) cannot be right because VC8 std::wstring is a typedef of std::basic_string<wchar_t>, whose constructor is named std::basic_string<>::basic_string. Real VC8 pair instantiation with an explicit copy-constructor specialization declaration matches all 101 bytes; checker reports only this name mismatch (score 4).
#include <string>
#include <utility>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);

struct GFxMovieDef : GRefCountBaseImpl {};
template<class T> struct GPtr {
    T* pObject; GPtr() : pObject(0) {}
    GPtr(const GPtr& other) { if (other.pObject) other.pObject->AddRef(); pObject = other.pObject; }
};
// FUNCTION: 0x00510AE0 std::pair<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > const ,GPtr<GFxMovieDef> >::pair
template std::pair<const std::wstring, GPtr<GFxMovieDef> >::pair(const std::wstring&, const GPtr<GFxMovieDef>&);

