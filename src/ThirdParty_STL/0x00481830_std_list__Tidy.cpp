#include <list>
#include <string>
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
struct GuiListObject { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void Release(int); };
struct GuiListPayload {
    int unk0;
    std::wstring text;
    GuiListObject* object;
    __forceinline ~GuiListPayload() { GuiListObject* p = object; if (p) p->Release(1); }
};
struct OnlineRec28 {
    int unk0;
    GuiListPayload payload;
    __forceinline ~OnlineRec28() {}
    bool operator==(const OnlineRec28&) const;
    bool operator<(const OnlineRec28&) const;
};
// FUNCTION: 0x00481830 std::list<OnlineRec28>::clear
template class std::list<OnlineRec28>;


