// Candidate for 0x006FA660 CSAreaList::RestoreStateOnAreas

class CCArea {
public:
    void RestoreStateOnObjects();
};

class CClientExoApp {
public:
    unsigned GetAreaById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
    int size() const { return first == 0 ? 0 : last - first; }
};
}

class CSAreaList {
public:
    class Entry {
    public:
        int id;
        int pad[17];
    };

    int pad0[0x2d];
    ECBase::ECDynArray<CSAreaList::Entry> entries;
    int updateCursor;   // 0xc4
    char pad1[0xdc - 0xc8];
    unsigned char prcScriptsRan;  // 0xdc

    void RestoreStateOnAreas();
};

// FUNCTION: 0x006FA660
void CSAreaList::RestoreStateOnAreas()
{
    unsigned i = 0;
    unsigned off = 0;
    for (; i < (unsigned)entries.size(); ++i, off += 0x48) {
        CSAreaList::Entry* e;
        if (i < (unsigned)entries.size()) {
            e = (CSAreaList::Entry*)((char*)entries.first + off);
        } else {
            e = &ECBase::ECDynArray<CSAreaList::Entry>::s_default;
        }
        CCArea* area = (CCArea*)g_clientExoApp->GetAreaById(e->id);
        if (area != 0) {
            area->RestoreStateOnObjects();
        }
    }
}
