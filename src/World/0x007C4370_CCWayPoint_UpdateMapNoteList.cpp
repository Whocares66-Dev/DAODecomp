class CClientExoApp {
public:
    unsigned int GetControlledCreatureAreaId();
};
extern CClientExoApp* g_clientExoApp;

class CCWayPoint;

class Core {
public:
    template<class T> int VectorIndexOf(T* value);
    template<class T> void VectorRemoveValue(T value);
};

namespace std {
template<class T> struct vector {
    void push_back(void* value);
};
}

namespace SmartData {
template<class A, class B, class C, class D> class Attribute {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    Core* GetAddress_0xC();
};
}
namespace ECBase { template<class T> class ECDynArray; }
typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, int, int, int> MapNotesAttribute;
class MapNoteList {
public:
    static MapNotesAttribute* GetMapNotes();
};

class CCWayPoint {
public:
    char pad0[0x254];
    int unk254;
    char pad1[0x440 - 0x258];
    int hasMapNote;
    int mapNoteEnabled;
    void UpdateMapNoteList();
};

// FUNCTION: 0x007C4370
void CCWayPoint::UpdateMapNoteList()
{
    if (hasMapNote != 0 && mapNoteEnabled != 0) {
        int area = unk254;
        if (area != -1 && area == (int)g_clientExoApp->GetControlledCreatureAreaId()) {
            { CCWayPoint* local = this;
            Core* v = MapNoteList::GetMapNotes()->GetAddress_0xC();
            if (v->VectorIndexOf<unsigned int>((unsigned int*)&local) == -1) {
                ((std::vector<void*>*)v)->push_back(&local);
            }
            }
            return MapNoteList::GetMapNotes()->slot9();
        }
    }
    { CCWayPoint* local = this;
    MapNoteList::GetMapNotes()->GetAddress_0xC()->VectorRemoveValue<void*>((void*)&local); }
    return MapNoteList::GetMapNotes()->slot9();
}

