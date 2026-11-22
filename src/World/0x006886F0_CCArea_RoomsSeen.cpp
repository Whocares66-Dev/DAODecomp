extern "C" void __cdecl _invalid_parameter_noinfo();
class Core {
public:
    template<class T> int VectorIndexOf(T* value);
    template<class T> bool VectorContains(T* value);
};
namespace std {
template<class T> class vector : public Core {
public:
    int unk0; T* first; T* last; T* end;
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { ((vector<void*>*)this)->_Tidy(); }
    unsigned int size();
    void push_back(T* value);
};
template<> unsigned int vector<unsigned int>::size();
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
class IRoomLayout {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58(int state, int flag);
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C(int flag);
    int pad4[4];
    unsigned int id;
};
class IAreaLayout {
public:
    virtual ~IAreaLayout();
    virtual unsigned int GetRoomCount();
    virtual void RoomAt();
    virtual IRoomLayout* GetRoomAtIndex(int index);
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
                    if (found.VectorIndexOf(&value) == -1) {
                        found.push_back(&value);
                    }
                    ECBase::ECDynArray<unsigned int>* r = &room->connected;
                    unsigned int j = 0;
                    if (r->size() > 0) {
                        do {
                            if (self->RoomsConnectedForSight((Visitor*)room, (*r)[j])) {
                                unsigned int* d = &(*r)[j];
                                if (found.VectorIndexOf(d) == -1) {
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
                if (self->roomsViewed.VectorIndexOf(v) == -1) {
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
                    IRoomLayout* room = chunks->GetRoomAtIndex(idx);
                    if (room != 0) {
                        unsigned int id = room->id;
                        if (found.VectorContains(&id)) {
                            room->vf58(1, 0);
                            room->vf7C(1);
                        } else {
                            id = room->id;
                            if (self->roomsViewed.VectorContains(&id)) {
                                room->vf58(2, 0);
                                room->vf7C(1);
                            } else {
                                room->vf58(0, 0);
                                room->vf7C(0);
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
