#include <intrin.h>
// Candidate for 0x0067CAD0 CCArea::ResumeAfterCutscene.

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
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void SetFadeEnabled(int enabled);
};

namespace EC {
class ChunkManager {
public:
    virtual void vf00();
    virtual unsigned int GetRoomCount();
    virtual void vf08();
    virtual IRoomLayout* GetRoomAtIndex(int index);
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
    virtual void vf70(int flag);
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

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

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

class CCArea {
public:
    void ResumeAfterCutscene();

    char pad0[0x3fc];
    unsigned char updateActive;
    char pad1[0x658 - 0x3fd];
    EC::ChunkManager* chunkManager;
    char pad2[0x690 - 0x65c];
    ECBase::ECDynArray<unsigned int> objectIds;
};

// FUNCTION: 0x0067CAD0
void CCArea::ResumeAfterCutscene()
{
    unsigned int count;
    updateActive = 1;
    EC::ChunkManager* cm = chunkManager;
    if (cm != 0) {
        int index = 0;
        unsigned int n = cm->GetRoomCount();
        if ((int)n > 0) {
            do {
                IRoomLayout* room = cm->GetRoomAtIndex(index);
                if (room != 0) {
                    room->SetFadeEnabled(1);
                }
                index = index + 1;
                n = cm->GetRoomCount();
            } while (index < (int)n);
        }
    }
    count = objectIds.size();
    for (unsigned int i = 0; i < count; ++i) {
        const unsigned int& id = objectIds[i];
        CClientExoApp* app = g_clientExoApp;
        CCObject* obj = app->GetObjectById(id);
        if (obj != 0) {
            obj->SetShownInRoom(1);
            obj->notHeldByCutscene = true;
        }
    }
}
