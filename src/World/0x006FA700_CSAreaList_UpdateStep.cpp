// Candidate for 0x006FA700 CSAreaList::UpdateStep

class CCArea {
public:
    int UpdateTimerAndEffects();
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
    T* At(unsigned int index);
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

    void RunPRCScripts();
    int UpdateStep();
};

// FUNCTION: 0x006FA700
int CSAreaList::UpdateStep()
{
    if (prcScriptsRan == 0) {
        RunPRCScripts();
        prcScriptsRan = 1;
    }
    int count = entries.size();
    int index = updateCursor;
    if (index < count && index >= 0) {
        CClientExoApp* app = g_clientExoApp;
        CSAreaList::Entry* e = (CSAreaList::Entry*)entries.At(index);
        CCArea* area = (CCArea*)app->GetAreaById(e->id);
        if (area != 0) {
            area->UpdateTimerAndEffects();
        }
        updateCursor = updateCursor + 1;
        return 1;
    }
    updateCursor = 0;
    return 0;
}
