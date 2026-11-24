#include "Map.h"

namespace ECResMan {
class Source {
public:
    virtual ~Source();
private:
    char pad0[0x65];
public:
    bool flag69;
};

class ResMan {
public:
    Source* MakeSource(ResMan* owner, int key, int c, int d, int e);
private:
    int sourceCount;
    int pad0[0x1e];
    Map<int, void*> sourceMakers;  // +0x7C, by resource kind: int-keyed (RegisterSourceMaker 0x004C6880 matches only so)
    char pad90[0x60 - 0x14];
};
}

// FUNCTION: 0x004C5BA0
ECResMan::Source* ECResMan::ResMan::MakeSource(ResMan* owner, int key, int c, int d, int e) {
    if (*(int*)((char*)owner + 0x14) != 0) {
        void*& fp = sourceMakers.FindValue(key);
        if (fp != 0) {
            Source* s = (Source*)((Source* (__stdcall*)(ResMan*, int, int, int, int))fp)(owner, c, 0, d, e);
            if (s != 0) {
                if (s->flag69) {
                    return s;
                }
                delete s;
            }
        }
    }
    return 0;
}
