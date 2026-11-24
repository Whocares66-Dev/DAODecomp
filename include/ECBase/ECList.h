#pragma once
#include <list>
#include <utility>

namespace ECBase {
// The engine list: a VC8 std::list (0xC bytes: allocator, head, size) followed by a
// fallback element that the cursor accessors return when they run off the end
// (GetPrev 0x006AD400 returns this+0xC for a list of pointers).
template<class T> class ECList : public std::list<T> {
public:
    // A position in the list and whether it is valid.
    typedef std::pair<typename std::list<T>::iterator, bool> Cursor;

    __forceinline ECList() {}
    // The list's head node (std::list::_Buynode, out of line), the fallback element and the size, one COMDAT per T
    // (<ECInput::Event> 0x0087DAC0: thiscall, the 16-byte fallback by value, ret 0x10; called by DeviceStates'
    // constructor 0x0087DD00 with a default-built Event). Defined in the file the exe places it in.
    explicit ECList(T fallback);

    T* GetNext(Cursor* cursor);  // 0x00406030
    T* GetPrev(Cursor* cursor);  // 0x006AD400
    T* GetFirst(Cursor* cursor);  // 0x004DF670 (folded: Stub::ListFrontOrDefault)
    T* GetNext_0xC(Cursor* cursor);  // 0x0071C190
    bool Contains(void* value);  // 0x00538ED0

    T unkC;  // the fallback element
};
}
