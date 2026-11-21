#pragma once
#include <string.h>
struct AttackRecord { int result, targetId, effectId; };
namespace Core { class PointerArray { public: void Free() throw(); }; }
template <class T> class FixedArray {
public:
    FixedArray(unsigned int count);
    ~FixedArray() { reinterpret_cast<Core::PointerArray*>(this)->Free(); }
    void Resize(unsigned int count);
    T* data;
    unsigned int count;
};
namespace std { struct wstring { int pad[7]; ~wstring(); }; }
struct CastRecord { int pad0[8]; std::wstring name; ~CastRecord() {} };
class AttackRecordList {
public:
    AttackRecordList();
    ~AttackRecordList();
    AttackRecord* Get(unsigned int index);
    FixedArray<unsigned int> hands;
    CastRecord* castRecord;
};
