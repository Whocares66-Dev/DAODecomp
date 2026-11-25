// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDCollection.h"
#include <string>
// Own members +0x40..+0x5F are not touched here (the strings sit at +0x60 and +0x7C, the ints at +0x98/+0x9C).
class CLCDStreamingText : public CLCDCollection { public: virtual HRESULT Initialize(); virtual void SetOrigin(POINT); virtual void SetOrigin(int, int); virtual void ResetUpdate(); virtual void OnDraw(CLCDGfx&); char unknown40[0x20]; std::wstring a,b; int x,y; CLCDStreamingText(); };
// Initializes the streaming text and its spacing.
// FUNCTION: 0x0089A530
CLCDStreamingText::CLCDStreamingText() { a.erase(a.begin(), a.end()); b.erase(b.begin(), b.end()); b.assign(L"   ",3); x=0; y=0; }
