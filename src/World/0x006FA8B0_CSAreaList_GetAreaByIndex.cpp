// Stand-in declarations for CSAreaList::GetAreaByIndex (0x006FA8B0)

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
    T* At(unsigned int index);
    unsigned size() const { return first == 0 ? 0 : last - first; }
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

    void* GetAreaByIndex(int index);
};

// FUNCTION: 0x006FA8B0
void* CSAreaList::GetAreaByIndex(int index)
{
    CClientExoApp* app = g_clientExoApp;
    if (index >= 0) {
        if (index < (int)entries.size()) {
            CSAreaList::Entry* e = entries.At(index);
            return (void*)app->GetAreaById(e->id);
        }
    }
    return 0;
}
