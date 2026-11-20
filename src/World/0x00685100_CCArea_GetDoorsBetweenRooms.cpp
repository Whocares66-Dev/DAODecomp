#include <windows.h>

void _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int size();
    void push_back(void* value);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    const T& operator[](unsigned int idx) const {
        if (idx < (this->first == 0 ? 0 : (unsigned int)(this->last - this->first))) {
            if (!(idx < (this->first == 0 ? 0 : (unsigned int)(this->last - this->first))))
                _invalid_parameter_noinfo();
            return *(this->first + idx);
        }
        return s_default;
    }
};
}

class CClientExoApp {
public:
    unsigned int GetPlaceableById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

struct DoorNode {
    int unk0;
    char* unk4;
};

struct DoorFind {
    DoorNode* node;
    char* entry;
    bool found;
    DoorFind() {}
    DoorFind(const DoorFind& o) : node(o.node), entry(o.entry), found(o.found) {}
};

struct DoorKey {
    unsigned int lo;
    unsigned int hi;
};

template<class K, class V>
struct Map {
    void* TryFind(void* out, void* key);
};

class CCArea {
public:
    int pad0[0x634 / 4];
    Map<unsigned long long, std::vector<unsigned int> > doorRoomMap;

    void GetDoorsBetweenRooms(unsigned int roomA, unsigned int roomB, std::vector<void*>* outDoors);
};

// FUNCTION: 0x00685100
void CCArea::GetDoorsBetweenRooms(unsigned int roomA, unsigned int roomB, std::vector<void*>* outDoors)
{
    unsigned int lo;
    unsigned int hi;
    if (roomA <= roomB) {
        lo = roomA;
        hi = roomB;
    } else {
        lo = roomB;
        hi = roomA;
    }
    DoorKey key;
    key.lo = lo;
    key.hi = hi;
    DoorFind found;
    DoorFind r = *(DoorFind*)doorRoomMap.TryFind(&found, &key);
    if (!r.found) {
        return;
    }
    char* entry = r.entry;
    if (r.node == 0) {
        _invalid_parameter_noinfo();
    }
    if (entry == r.node->unk4) {
        _invalid_parameter_noinfo();
    }
    ECBase::ECDynArray<unsigned int>* doors = (ECBase::ECDynArray<unsigned int>*)(r.entry + 0x14);
    for (unsigned int idx = 0; idx < doors->size(); ++idx) {
        roomA = g_clientExoApp->GetPlaceableById((*doors)[idx]);
        if (roomA != 0) {
            outDoors->push_back(&roomA);
        }
    }
}
