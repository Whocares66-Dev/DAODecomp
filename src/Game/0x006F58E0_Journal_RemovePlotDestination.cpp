#include "ECBase/ECString.h"
#include <new>
// PlotDestinationMap.h supplies its own layout-only STL and string types.
// Keep them separate from the library types used by ECString.h.
#define std PlotMapStorage
#define ECString PlotMapString
#include "PlotDestinationMap.h"
#undef ECString
#undef std

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct PlotFindResult {
    void* head;
    char* node;
    bool found;
};

struct TagNode {
    char pad0[0x28];
    std::vector<std::wstring> list;
};

struct PlotListOperations {
    void Vector_RemoveValue(void* value);
};
struct PlotMapOperations {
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
        ((PlotListOperations*)list)->Vector_RemoveValue(plotGuid);
        char* first = (char*)list->pad[1];
        char* last = (char*)list->pad[2];
        if (first == 0 || (last - first) / (int)sizeof(std::wstring) == 0) {
            ((PlotMapOperations*)map)->FUN_006F36E0(&r, r.head, n);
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
