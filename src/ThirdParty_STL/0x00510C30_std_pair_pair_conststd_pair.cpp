// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x004C2510 std::wstring::wstring(const std::wstring&) cannot be right as a linker symbol because VC8 std::wstring is a typedef of std::basic_string<wchar_t,...>; the real header emits std::basic_string<>::basic_string. All 101 bytes match; checker rejects the typedef-expanded name.
#include <string>
#include <utility>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::basic_string(const basic_string&); }
class GFxMovieView {
public:
    int unk0, unk4;
    struct VTable { void (__thiscall *AddRef)(GFxMovieView*); } *unk8;
};
template<class T> class GPtr {
public:
    T* pObject;
    GPtr() : pObject(0) {}
    GPtr(const GPtr& other) {
        if (other.pObject) other.pObject->unk8->AddRef(other.pObject);
        pObject = other.pObject;
    }
    ~GPtr();
};
// FUNCTION: 0x00510C30 std::pair::pair
typedef std::pair<const std::wstring, GPtr<GFxMovieView> > MoviePair;
MoviePair* make_copy(const MoviePair& p) { return new MoviePair(p); }




