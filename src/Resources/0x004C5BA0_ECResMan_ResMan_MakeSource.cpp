namespace Core {
template<class K, class V>
class Map {
public:
    V* MapFindValue(const K* key);
};
}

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
    Source* MakeSource(ResMan* owner, unsigned key, int c, int d, int e);
private:
    int sourceCount;
    int pad0[0x1e];
    char mapStorage[0x60];
};
}

// FUNCTION: 0x004C5BA0
ECResMan::Source* ECResMan::ResMan::MakeSource(ResMan* owner, unsigned key, int c, int d, int e) {
    if (*(int*)((char*)owner + 0x14) != 0) {
        Core::Map<unsigned int, void*>* m = (Core::Map<unsigned int, void*>*)((char*)this + 0x7c);
        void** fp = m->MapFindValue(&key);
        if (*fp != 0) {
            Source* s = (Source*)((Source* (__stdcall*)(ResMan*, int, int, int, int))*fp)(owner, c, 0, d, e);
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
