#include <windows.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

namespace std {
class wstring { public: int pad[7]; };
template<class T> class vector { public: vector(unsigned int count); int pad[4]; };
struct TreeIter { int ptr; int head; };
template<class A, class B> struct pair { pair(); A first; B second; };
}

namespace Multithreading {

}

namespace ECBase {
template<class T> class ECList {
public:
    void* ListFrontOrDefault(std::pair<std::TreeIter, bool>* it);
    void* GetNext_0xC(std::pair<std::TreeIter, bool>* it);
private:
    int pad[0x41];
};
}

class StringList {
public:
    bool Contains(void* str);
};

namespace ECResMan {
struct SourceData {
    int pad[0x19];
    bool closed;
    bool open;
};

class DirectorySource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int GetSortRank();
    void Rescan();
    SourceData data;
};

class ResMan {
public:
    std::vector<std::wstring>* RescanDirectorySources(StringList* names);
private:
    int unk0;
    ECBase::ECList<int> list;
    std::vector<std::wstring>* sourcesOut;
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x004C6920
std::vector<std::wstring>* ECResMan::ResMan::RescanDirectorySources(StringList* names) {
    std::vector<std::wstring>* result = 0;
    if (mutex.Lock(-1) == 1) {
        if (sourcesOut == 0) {
            sourcesOut = new std::vector<std::wstring>(0);
            std::pair<std::TreeIter, bool> it;
            DirectorySource* src = *(DirectorySource**)list.ListFrontOrDefault(&it);
            while (it.second) {
                if (src->data.open && !src->data.closed &&
                    (src->GetSortRank() == 0 || src->GetSortRank() == 1) &&
                    names->Contains(&src->data) == 1) {
                    src->Rescan();
                }
                src = *(DirectorySource**)list.GetNext_0xC(&it);
            }
            result = sourcesOut;
            sourcesOut = 0;
        }
        mutex.Unlock();
    }
    return result;
}
