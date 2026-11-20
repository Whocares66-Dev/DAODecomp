void operator_delete(void*);
namespace std { struct wstring { int pad[7]; ~wstring(); }; }
namespace ECBase { template<class T> struct ECStaticArray { static T s_default; }; template<class T> T ECStaticArray<T>::s_default; }
struct AttackRecord { int result, targetId, effectId; };
struct CastRecord { int pad0[8]; std::wstring name; ~CastRecord() {} };
namespace Core { class PointerArray { public: AttackRecord** data; unsigned count; void Free() throw(); ~PointerArray() { Free(); } }; }
class AttackRecordList : public Core::PointerArray { public: CastRecord* castRecord; ~AttackRecordList(); };
// FUNCTION: 0x00697150
AttackRecordList::~AttackRecordList() {
    for (unsigned i = 0; i < count; ++i) {
        AttackRecord** slot = i >= count ? &ECBase::ECStaticArray<AttackRecord*>::s_default : &data[i];
        if (*slot) {
            slot = i >= count ? &ECBase::ECStaticArray<AttackRecord*>::s_default : &data[i];
            operator_delete(*slot);
            slot = i >= count ? &ECBase::ECStaticArray<AttackRecord*>::s_default : &data[i];
            *slot = 0;
        }
    }
    if (castRecord) { delete castRecord; castRecord = 0; }
}

