#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
namespace std { class wstring { public: wstring(const char*); ~wstring(); int pad[7]; }; }
namespace std { template<class A, class B> struct pair { A first; B second; ~pair() { if (second) delete second; } }; template<class T> class deque { public: void push_back(const T&); }; }
// MessageRegistry.h omits the static factory defined in Messages_FromCallbackText.
std::pair<void*, Message*> __cdecl FUN_00524BE0(const std::wstring&);
class GuiFSCommand { public: static void PostMessage(int, const char*); };
// FUNCTION: 0x0051B680
void GuiFSCommand::PostMessage(int unused, const char* text) {
    std::pair<void*, Message*> m = FUN_00524BE0(text);
    reinterpret_cast<std::deque<std::pair<void*, Message*> >*>(MessageRegistry::Get())->push_back(m);
}


