#pragma once
#include "ECBase/ECList.h"

namespace Core {
// The engine's queue, 0x10 bytes: an ECBase::ECList (a VC8 std::list, then the fallback element at +0xC).
// Its constructor 0x004C5C60 stores the fallback (0x004C5C6F); PopFront 0x005671E0 returns it when empty
// (0x00567219). ISceneInstance::GetObjects hands its queue out as the ECList.
template<class T> class ListQueue : public ECBase::ECList<T> {
public:
    ListQueue(T fallback);  // 0x004C5C60
    ~ListQueue() throw();   // out of line, folded with the list's own destructor (e.g. 0x005744E0)
    T PopFront();           // 0x005671E0
    T PopBack();            // 0x004729A0
};
}
