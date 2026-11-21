struct OnlineRec40A { int data[16]; };
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    void erase(unsigned index);
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void* operator[](unsigned index);
};
}
class HttpManager {
public:
    int proto;
    int pad4[19];
    int unk50;
    ECBase::ECDynArray<OnlineRec40A> recs;
    void Update();
    int InitiateRequest(void* request);
    void UpdateDownload();
    void UpdateUpload();
};
// FUNCTION: 0x00491180
void HttpManager::Update() {
    if (proto == 0) return;
    if (unk50 != 0) {
        if (unk50 == 1) { UpdateDownload(); return; }
        if (unk50 == 2) { UpdateUpload(); }
        return;
    }
    if (recs.size() > 0) {
        InitiateRequest(recs[0]);
        recs.erase(0);
    }
}
