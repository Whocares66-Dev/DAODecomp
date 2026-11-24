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

    T* GetNext(Cursor* cursor);  // 0x00406030
    T* GetPrev(Cursor* cursor);  // 0x006AD400
    T* GetFirst(Cursor* cursor);  // 0x004DF670 (folded: Stub::ListFrontOrDefault)
    T* GetNext_0xC(Cursor* cursor);  // 0x0071C190
    bool Contains(void* value);  // 0x00538ED0

    T unkC;  // the fallback element
};
}
