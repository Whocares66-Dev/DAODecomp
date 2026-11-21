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
    virtual void SetSeen(int, int);
    virtual void UpdateDarkness(float);
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void SetFadeEnabled(int);
    virtual void vf74();
    virtual void vf78();
    virtual void Show(int);
};

namespace EC {
class ChunkManager {
public:
    virtual ~ChunkManager();
    virtual int GetRoomCount();
    virtual void vf08();
    virtual IRoomLayout* GetRoomAtIndex(int index);
};
}

void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;

    __forceinline unsigned size() const {
        return first == 0 ? 0 : last - first;
    }

    __forceinline T& operator[](unsigned i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
};
}

namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
    static T s_default;

    __forceinline T& operator[](unsigned i) {
        if (i < this->size())
            return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

class CCObject {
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
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void SetShownInRoom(int shown);
    char pad4[0x23D - 4];
    bool notHeldByCutscene;
};

class CCParty {
public:
    int IsInParty(unsigned int id);
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    char pad0[0x3FC];
    unsigned char updateActive;
    char pad1[0x608 - 0x3FD];
    unsigned char roomsSeenDirty;
    char pad2[0x658 - 0x609];
    EC::ChunkManager* chunkManager;
    char pad3[0x690 - 0x65C];
    ECBase::ECDynArray<unsigned int> objectIds;

    void SuspendForCutscene(int emit);
};

// FUNCTION: 0x0067C980
void CCArea::SuspendForCutscene(int emit)
{
    if (chunkManager != 0) {
        EC::ChunkManager* layout = chunkManager;
        int roomIndex = 0;
        int roomCount = layout->GetRoomCount();
        if (roomCount > 0) {
            do {
                IRoomLayout* room = layout->GetRoomAtIndex(roomIndex);
                if (room != 0) {
                    room->SetSeen(1, 1);
                    room->Show(1);
                    room->SetFadeEnabled(0);
                    room->UpdateDarkness(0.0f);
                }
                ++roomIndex;
                roomCount = layout->GetRoomCount();
            } while (roomIndex < roomCount);
        }
        roomsSeenDirty = 1;
    }
    updateActive = 0;

    unsigned int objectCount = objectIds.size();
    unsigned int index = 0;
    if (index < objectCount) {
        do {
            CCObject* object = g_clientExoApp->GetObjectById(objectIds[index]);
            if (object != 0) {
                if (g_clientExoApp->GetParty()->IsInParty(objectIds[index])) {
                    object->SetShownInRoom(0);
                    object->notHeldByCutscene = false;
                } else {
                    object->SetShownInRoom(emit);
                }
            }
            ++index;
        } while (index < objectCount);
    }
}
