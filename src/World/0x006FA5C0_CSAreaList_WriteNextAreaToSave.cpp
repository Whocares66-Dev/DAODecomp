// Candidate for 0x006FA5C0 CSAreaList::WriteNextAreaToSave.

class CCArea {
public:
    void WriteToSave();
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
    ECBase::ECDynArray<CSAreaList::Entry> entries;   // 0xb4
    int pad1;   // 0xc4
    int buildCursor;   // 0xc8

    int WriteNextAreaToSave();
};

// FUNCTION: 0x006FA5C0
int CSAreaList::WriteNextAreaToSave()
{
    if (buildCursor < entries.size()) {
        unsigned idx = buildCursor;
        CSAreaList::Entry* e;
        if (idx < (unsigned)entries.size()) {
            e = &entries.first[idx];
        } else {
            e = &ECBase::ECDynArray<CSAreaList::Entry>::s_default;
        }
        CCArea* area = (CCArea*)g_clientExoApp->GetAreaById(e->id);
        buildCursor = buildCursor + 1;
        if (area != 0) {
            area->WriteToSave();
            return 1;
        }
    }
    return 0;
}
