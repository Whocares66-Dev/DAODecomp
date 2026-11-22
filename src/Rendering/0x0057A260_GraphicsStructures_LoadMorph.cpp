#include <windows.h>
#include "GraphicsStructures/MorphBuilderXML.h"
#include "Resources.h"  // verified class header (tools/adopt.py)
namespace std {
// Additional out-of-line STL operation; storage comes from the verified header.
template<class Char> class basic_string : public wstring {
public:
    unsigned find(const wstring&, unsigned) const;
};
}
extern std::wstring g_emptyString, g_xmlExtension;
extern int DAT_00AF046C;
class String { public: std::wstring ToLowerAscii(); };
namespace General { class SafePointer { public: SafePointer& Assign(void*); }; }
namespace Multithreading { template<class T> class SynchSafePointer { public: void* p; SynchSafePointer(void*); ~SynchSafePointer(); }; }
namespace ECResMan { bool __cdecl IsValidResourceName(void*, bool); }
__forceinline Resources::~Resources() { Release(); }
namespace XMLParser2 { class ExpatParser { public: int pad[5]; ExpatParser(); ~ExpatParser(); bool Parse(void*, int, void*); }; }
// __noop() supplies zero late enough for VC8 to compare against the zero in BL.
__forceinline bool IsNonzero(bool value) { return value != __noop(); }
namespace GraphicsStructures {
// FUNCTION: 0x0057A260
Multithreading::SynchSafePointer<int> __cdecl LoadMorph(String* name, void* device) {
    static char s_morExtension[28];
    Multithreading::SynchSafePointer<int> result(0);
    std::wstring lower = name->ToLowerAscii();
    unsigned idx = ((const std::basic_string<wchar_t>&)lower).find(*(std::wstring*)s_morExtension, 0);
    std::wstring* right = idx != -1 ? &g_emptyString : (std::wstring*)s_morExtension;
    std::wstring a = lower + (const wchar_t*)right;
    std::wstring b = a + (const wchar_t*)&g_xmlExtension;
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
