// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include <string>
class CLCDCollection { public: CLCDCollection(); virtual ~CLCDCollection(); char pad[0x5c]; };
class CLCDStreamingText : public CLCDCollection { public: std::wstring a,b; int x,y; CLCDStreamingText(); };
// Initializes the streaming text and its spacing.
// FUNCTION: 0x0089A530
CLCDStreamingText::CLCDStreamingText() { a.erase(a.begin(), a.end()); b.erase(b.begin(), b.end()); b.assign(L"   ",3); x=0; y=0; }
