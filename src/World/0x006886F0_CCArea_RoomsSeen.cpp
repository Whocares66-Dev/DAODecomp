#include "IAreaLayout.h"  // verified class header (tools/adopt.py)
namespace Core {
template<class T> int __fastcall VectorIndexOf(std::vector<T>* values, void*, T* value);
template<class T> bool __fastcall VectorContains(std::vector<T>* values, void*, T* value);
}
namespace std {
template<> unsigned vector<int>::size() const;
template<> class vector<void*> {
public:
    int unk0; void** first; void** last; void** end;
    void _Tidy() throw();
};
template<> class vector<unsigned int> {
public:
    int unk0; unsigned int* first; unsigned int* last; unsigned int* end;
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { ((vector<void*>*)this)->_Tidy(); }
    unsigned int size();
    void push_back(unsigned int* value);
};
}
namespace ECBase {
template<class T> struct ECDynArray : public std::vector<T> {
    ECDynArray(unsigned int n) : std::vector<T>(n) {}
    static T s_default;
    __forceinline unsigned int Count() const { return this->first == 0 ? 0 : this->last - this->first; }
    __forceinline T& operator[](unsigned int i) { if (i < Count()) { if (!(i < Count())) _invalid_parameter_noinfo(); return this->first[i]; } return s_default; }
};
}
class Visitor;
class CRoom : public IRoomLayout {
public:
    virtual void CountModelUses();
    virtual void Show(int flag);
    __forceinline void SetSeen(int state, int immediate) {
        typedef void (__thiscall *SetSeenMethod)(IRoomLayout*, int, int);
        reinterpret_cast<SetSeenMethod>((*reinterpret_cast<void***>(this))[0x58 / 4])(this, state, immediate);
    }
};
namespace EC { class ChunkManager : public IAreaLayout {}; }
class Room {
public:
    int pad0[0xb0/4];
    ECBase::ECDynArray<unsigned int> connected;
};
class CCArea {
public:
    Room* GetRoomById(int id);
    unsigned int GetRoomCount();
    bool RoomsConnectedForSight(Visitor* visitor, unsigned int roomId);
    void RoomsSeen(ECBase::ECDynArray<int>* param_1);
    int pad0[0x460/4];
    std::vector<unsigned int> roomsViewed;
    char pad1[0x608 - 0x470];
    unsigned char roomsSeenDirty;
    char pad2[0x658 - 0x609];
    EC::ChunkManager* chunkManager;
};

// FUNCTION: 0x006886F0
void CCArea::RoomsSeen(ECBase::ECDynArray<int>* param_1)
{
    static int s_roomsSeenDisabled;
    CCArea* self = this;
    if (self->GetRoomCount() != 0 && !s_roomsSeenDisabled) {
        self->roomsSeenDirty = 0;
        unsigned int i = 0;
        ECBase::ECDynArray<unsigned int> found(i);
        if (param_1->size() > 0) {
            do {
                Room* room = self->GetRoomById((*param_1)[i]);
                if (room != 0) {
                    unsigned int value = (*param_1)[i];
                    if (reinterpret_cast<int (__thiscall*)(std::vector<unsigned>*, unsigned*)>(Core::VectorIndexOf<unsigned>)(&found, &value) == -1) {
                        found.push_back(&value);
                    }
                    ECBase::ECDynArray<unsigned int>* r = &room->connected;
                    unsigned int j = 0;
                    if (r->size() > 0) {
                        do {
                            if (self->RoomsConnectedForSight((Visitor*)room, (*r)[j])) {
                                unsigned int* d = &(*r)[j];
                                if (reinterpret_cast<int (__thiscall*)(std::vector<unsigned>*, unsigned*)>(Core::VectorIndexOf<unsigned>)(&found, d) == -1) {
                                    found.push_back(d);
                                }
                            }
                            j++;
                        } while (j < r->size());
                    }
                }
                i++;
            } while (i < param_1->size());
        }
        unsigned int n;
        if (found.first == 0) n = 0;
        else n = (unsigned int)(found.last - found.first);
        unsigned int k = 0;
        if (n > 0) {
            do {
                unsigned int* v = &found[k];
                if (reinterpret_cast<int (__thiscall*)(std::vector<unsigned>*, unsigned*)>(Core::VectorIndexOf<unsigned>)(&self->roomsViewed, v) == -1) {
                    self->roomsViewed.push_back(v);
                }
                k++;
            } while (k < n);
        }
        EC::ChunkManager* chunks = self->chunkManager;
        if (chunks != 0) {
            int idx = 0;
            int count = chunks->GetRoomCount();
            if (count > 0) {
                do {
                    CRoom* room = static_cast<CRoom*>(chunks->GetRoomAtIndex(idx));
                    if (room != 0) {
                        unsigned int id = room->roomId;
                        if (reinterpret_cast<bool (__thiscall*)(std::vector<unsigned>*, unsigned*)>(Core::VectorContains<unsigned>)(&found, &id)) {
                            room->SetSeen(1, 0);
                            room->Show(1);
                        } else {
                            id = room->roomId;
                            if (reinterpret_cast<bool (__thiscall*)(std::vector<unsigned>*, unsigned*)>(Core::VectorContains<unsigned>)(&self->roomsViewed, &id)) {
                                room->SetSeen(2, 0);
                                room->Show(1);
                            } else {
                                room->SetSeen(0, 0);
                                room->Show(0);
                            }
                        }
                    }
                    idx++;
                    count = chunks->GetRoomCount();
                } while (idx < count);
            }
        }
    }
}
