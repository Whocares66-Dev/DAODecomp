#include <intrin.h>
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned int size() const { _ReadWriteBarrier(); return first ? last - first : 0; }
    void erase(unsigned int index);
};
}
class Conversation {
public:
    struct Participant { unsigned int objectId; unsigned char unk4; unsigned char marked; char pad[14]; };
    char pad0[0x70];
    std::vector<Participant> participants;
    template<class T> struct VectorAtOrEmpty {
        static T s_empty;
        struct Access { T* participant; unsigned index; };
        static __forceinline Access At(std::vector<T>& v, unsigned int i, unsigned offset) {
            if (i < v.size()) { _ReadWriteBarrier(); Access result = { reinterpret_cast<T*>(reinterpret_cast<char*>(v.first) + offset), i }; return result; }
            Access result = { &s_empty, i }; return result;
        }
    };
    bool ReleaseAllParticipants(bool onlyMarked);
    void RemoveMarkedParticipants();
};
// FUNCTION: 0x007F12E0
void Conversation::RemoveMarkedParticipants()
{
    ReleaseAllParticipants(true);
    unsigned i = 0;
    std::vector<Participant>& v = participants;
    unsigned offset = 0;
    while (i < v.size()) {
        VectorAtOrEmpty<Participant>::Access access = VectorAtOrEmpty<Participant>::At(v, i, offset);
        if (access.participant->marked) {
            v.erase(access.index);
            --access.index;
            offset -= sizeof(Participant);
        }
        i = access.index + 1;
        offset += sizeof(Participant);
    }
}
