extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x007C9E30 ExploredAreaMap::UpdateMapNoteVisibility.

namespace std {
template<class T> struct vector {
    int pad0;
    T* first;
    T* last;
    int size();

};
}

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline unsigned int Count() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& ElementAt(unsigned int n) {
        if (!(n < Count())) _invalid_parameter_noinfo();
        return *(first + n);
    }
};
}

class CCWayPoint;

class Stub {
public:
    ECBase::ECDynArray<CCWayPoint*>* GetAddress_0xC();
};

class MapNoteList {
public:
    static void* __cdecl GetMapNotes();
};

class Journal {
public:
    int GetPlotGiverCount();
    unsigned int GetPlotGiverId(unsigned int index);
    int GetPlotDestinationCount();
    unsigned int GetPlotDestinationObjectId(unsigned int index);
};

class CCObject {
public:
    void SetMapNoteVisible(unsigned char visible);
};

class CClientExoApp {
public:
    Journal* GetJournal();
    CCObject* GetObjectById(unsigned int id);
};

class CClientOptions {
public:
    char pad0[0xA8];
    SmartData::Attribute field_0xA8;
};

extern CClientExoApp* g_clientExoApp;
extern CClientOptions* g_ClientOptions;

class ExploredAreaMap {
public:
    char pad0[0x10];
    unsigned char* bits;
    void UpdateMapNoteVisible(unsigned int objectId);
    void UpdateMapNoteVisibility();
};

// FUNCTION: 0x007C9E30
void ExploredAreaMap::UpdateMapNoteVisibility()
{
    ExploredAreaMap* savedThis = this;
    ECBase::ECDynArray<CCWayPoint*>* v = ((Stub*)MapNoteList::GetMapNotes())->GetAddress_0xC();
    unsigned int i = 0;
    if ((unsigned int)v->size() > 0) {
        do {
            CCWayPoint** p;
            CCWayPoint** first = v->first;
            if (first != 0 && i < v->Count()) p = &v->ElementAt(i);
            else p = &ECBase::ECDynArray<CCWayPoint*>::s_default;
            unsigned int id = ((SmartData::Attribute*)((unsigned int)*p + 4))->Get();
            UpdateMapNoteVisible(id);
            i = i + 1;
        } while (i < (unsigned int)v->size());
    }
    Journal* __restrict journal = g_clientExoApp->GetJournal();
    if (journal != 0) {
        int giverCount = journal->GetPlotGiverCount();
        i = 0;
        for (; (int)i < giverCount; ++i) {
            unsigned int objectId = journal->GetPlotGiverId(i);
            UpdateMapNoteVisible(objectId);
        }
        bool useObj = g_ClientOptions->field_0xA8.Get() > 1;
        int destCount = journal->GetPlotDestinationCount();
        for (int k = 0; k < destCount; ++k) {
            if (useObj) {
                CClientExoApp* app = g_clientExoApp;
                unsigned int id = journal->GetPlotDestinationObjectId(k);
                CCObject* o = app->GetObjectById(id);
                if (o != 0)
                    o->SetMapNoteVisible(1);
            } else {
                unsigned int id = journal->GetPlotDestinationObjectId(k);
                savedThis->UpdateMapNoteVisible(id);
            }
        }
    }
}
