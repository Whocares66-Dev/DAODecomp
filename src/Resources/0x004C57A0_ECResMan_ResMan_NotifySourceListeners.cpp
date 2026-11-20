namespace std {
template<class T> class vector {
public:
    unsigned size() const { return unk4 == 0 ? 0 : (unsigned)(unk8 - unk4); }
    T& operator[](unsigned index) { return unk4[index]; }
    int unk0;
    T* unk4;
    T* unk8;
    T* unkC;
};
}
typedef void (__stdcall *ListenerFn)(int, void*);
extern ListenerFn DAT_00C2BE2C;

namespace ECResMan {
class ResMan {
public:
    void NotifySourceListeners(int event, void* source);
    ListenerFn& ListenerAt(unsigned i) {
        if (i < vec.size()) return vec[i];
        return DAT_00C2BE2C;
    }
    unsigned ListenerCount() { return vec.size(); }
private:
    int pad0[0x4b];
    std::vector<ListenerFn> vec;
};
}


// FUNCTION: 0x004C57A0
void ECResMan::ResMan::NotifySourceListeners(int event, void* source) {
    unsigned count = ListenerCount();
    for (unsigned i = 0; i < count; ++i) {
        ListenerAt(i)(event, source);
    }
}
