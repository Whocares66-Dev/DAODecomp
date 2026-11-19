namespace DirtySDK {
void ProtoHttpDestroy(int proto);
}

struct OnlineRec40A;

namespace std {
template<class T> struct vector {
    int first, last, end, unk;
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
template<> struct vector<OnlineRec40A> {
    int first, last, end, unk;
    void _Tidy() throw();
    ~vector();
};
}

class HttpManager {
public:
    int proto;  // +0x00
    char pad4[0x50];
    std::vector<OnlineRec40A> recs54;  // +0x54
    int pad64[4];
    ~HttpManager();
};

// FUNCTION: 0x004908A0
HttpManager::~HttpManager()
{
    if (proto != 0) {
        DirtySDK::ProtoHttpDestroy(proto);
        proto = 0;
    }
    ((std::vector<int>*)&pad64)->_Tidy();
}
