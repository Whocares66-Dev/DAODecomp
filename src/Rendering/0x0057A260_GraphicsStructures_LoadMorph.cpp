#include <windows.h>
#include "GraphicsStructures/MorphBuilderXML.h"
namespace std {
struct wstring { char pad[28]; ~wstring(); unsigned find(const wstring&, unsigned) const; wstring operator+(const wstring&) const; };
}
extern std::wstring g_emptyString, g_xmlExtension;
extern int DAT_00AF046C;
class String { public: std::wstring ToLowerAscii(); };
namespace General { class SafePointer { public: SafePointer& Assign(void*); }; }
namespace Multithreading { template<class T> class SynchSafePointer { public: void* p; SynchSafePointer(void*); ~SynchSafePointer(); }; }
namespace ECResMan { bool __cdecl IsValidResourceName(void*, bool); }
class Resources { public: void* resource; static Resources __cdecl Find(void*, unsigned); int Size(); void* Data(); void Release(); ~Resources() { Release(); } };
namespace XMLParser2 { class ExpatParser { public: int pad[5]; ExpatParser(); ~ExpatParser(); bool Parse(void*, int, void*); }; }
// __noop() supplies zero late enough for VC8 to compare against the zero in BL.
__forceinline bool IsNonzero(bool value) { return value != __noop(); }
// Declaration issues to reconcile before filing this byte-exact candidate:
// - 0x004C3360 is named std::operator+ in the address library, but receives
//   this in ECX and the hidden return pointer and right operand on the stack.
//   The member declaration above matches those bytes, but not that free name.
// - Resources.h cannot currently be included with the required wstring::find:
//   its consolidated wstring declaration does not declare that method.
namespace GraphicsStructures {
// FUNCTION: 0x0057A260
Multithreading::SynchSafePointer<int> __cdecl LoadMorph(String* name, void* device) {
    static char s_morExtension[28];
    Multithreading::SynchSafePointer<int> result(0);
    std::wstring lower = name->ToLowerAscii();
    unsigned idx = lower.find(*(std::wstring*)s_morExtension, 0);
    std::wstring* right = idx != -1 ? &g_emptyString : (std::wstring*)s_morExtension;
    std::wstring a = lower + *right;
    std::wstring b = a + g_xmlExtension;
    if (ECResMan::IsValidResourceName(&b, false)) {
        Resources res = Resources::Find(&b, DAT_00AF046C);
        if (res.resource) {
            XMLParser2::ExpatParser parser;
            MorphBuilderXML builder(device);
            if (IsNonzero(parser.Parse(res.Data(), res.Size(), &builder)))
                ((General::SafePointer*)&result)->Assign(builder.TakeMorph());
        }
    }
    if (!result.p) {
        Resources res = Resources::Find(&a, DAT_00AF046C);
        if (res.resource) {
            MorphBuilderXML builder(device);
            if (IsNonzero(builder.Load(&res)))
                ((General::SafePointer*)&result)->Assign(builder.TakeMorph());
        }
    }
    return result;
}
}
