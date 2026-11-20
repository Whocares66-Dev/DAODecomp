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
struct GuiListEntry {
    int unk0;
    GuiListPayload payload;
    __forceinline ~GuiListEntry() {}
    bool operator==(const GuiListEntry&) const;
    bool operator<(const GuiListEntry&) const;
};
// FUNCTION: 0x0060FBB0 std::list<GuiListEntry>::clear
template class std::list<GuiListEntry>;

