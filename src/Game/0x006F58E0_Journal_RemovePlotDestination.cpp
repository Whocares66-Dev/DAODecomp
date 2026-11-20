#include <intrin.h>
// Candidate for 0x006F58E0 Journal::RemovePlotDestination.

struct PlotFindResult {
    void* head;
    char* node;
    bool found;
};

namespace std { struct wstring { int pad[7]; }; template<class T> struct vector {
    int unk0;
    char* first;
    char* last;
    void Vector_RemoveValue(void* value);
}; }

struct TagNode {
    char pad0[0x28];
    std::vector<std::wstring> list;
};

namespace ECBase { struct ECString {}; template<class T> struct ECDynArray {}; }
class PlotDestinationMap {
public:
    char pad0[0x38];

    void FUN_006F36E0(void* a, void* b, void* c);
};

class CCObject;

class CCModule {
public:
    unsigned int ForScript_GetObjectByTag(void* tag, int index);
};

class CClientExoApp {
public:
    CCModule* GetModule();
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;
void __cdecl _invalid_parameter_noinfo();

class Journal {
public:
    char pad0[0x118];
    PlotDestinationMap plotDestinationMap;
    template<class K, class V> void MapTryFind(PlotFindResult* out, void* key);
    void RebuildPlotDestinations();
    void RemovePlotDestination(void* tag, void* plotGuid);
};

// FUNCTION: 0x006F58E0
void Journal::RemovePlotDestination(void* tag, void* plotGuid)
{
    Journal* volatile self = this;
    PlotFindResult r;
    void* key = tag;
    PlotDestinationMap* map = &plotDestinationMap;
    ((Journal*)map)->MapTryFind<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >(&r, key);
    if (r.found) {
        void* head = r.head; _ReadWriteBarrier();
        if (head == 0) {
            _invalid_parameter_noinfo();
        }
        TagNode* n = (TagNode*)r.node;
        if ((char*)n == ((char**)head)[1]) {
            _invalid_parameter_noinfo();
        }
        
        std::vector<std::wstring>* list = &n->list;
        list->Vector_RemoveValue(plotGuid);
        if (list->first == 0 || (list->last - list->first) / 28 == 0) {
            map->FUN_006F36E0(&r, r.head, n);
            int count = 0;
            unsigned int id = g_clientExoApp->GetModule()->ForScript_GetObjectByTag(key, count);
            while (id != 0xffffffff) {
                CCObject* obj = g_clientExoApp->GetObjectById(id);
                if (obj != 0) {
                    typedef void (__thiscall *SetPlotDestinationFn)(void*, int);
                    SetPlotDestinationFn fn = (SetPlotDestinationFn)((*(void***)obj)[0x184 / 4]);
                    fn(obj, 0);
                }
                ++count;
                id = g_clientExoApp->GetModule()->ForScript_GetObjectByTag(key, count);
            }
        }
    }
    self->RebuildPlotDestinations();
}










