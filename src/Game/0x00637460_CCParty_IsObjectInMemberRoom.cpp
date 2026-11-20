// Candidate for 0x00637460 CCParty::IsObjectInMemberRoom.
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int allocPad;
    T* first;
    T* last;
    T* end;
    vector(int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    unsigned size() const {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    ECDynArray(int n) : std::vector<T>(n) {}
    T& operator[](unsigned n) {
        if (!(n < this->size())) _invalid_parameter_noinfo();
        return this->first[n];
    }
    T* At(unsigned i) {
        if (i < this->size())
            return &(*this)[i];
        return &s_default;
    }
};
}

struct RoomData {
    char pad0[0x6a8];
    int a6a8;
    int a6ac;
};

class MemberRoomObj {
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
    virtual RoomData* GetRoomData();
    char pad0[0x14c];
    int roomId;
};

class CCParty {
public:
    void GatherMemberRooms(std::vector<int>* out, bool flag);
    bool IsObjectInMemberRoom(void* obj);
};

// FUNCTION: 0x00637460
bool CCParty::IsObjectInMemberRoom(void* obj)
{
    MemberRoomObj* o = (MemberRoomObj*)obj;
    RoomData* room = o->GetRoomData();
    ECBase::ECDynArray<int> v(0);
    this->GatherMemberRooms(&v, false);
    for (unsigned i = 0; i < v.size(); ++i) {
        int id = o->roomId;
        if (id == *v.At(i)) {
            return true;
        }
        if (room != 0) {
            id = room->a6a8;
            if (id == *v.At(i)) {
                return true;
            }
            id = room->a6ac;
            if (id == *v.At(i)) {
                return true;
            }
        }
    }
    return false;
}
