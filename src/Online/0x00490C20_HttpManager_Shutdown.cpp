// Candidate for 0x00490C20 HttpManager::Shutdown.

namespace std {
template <class T>
struct vector {
    void _Tidy(unsigned char built) throw();
    ~vector() { _Tidy(0); }
};
}

struct OnlineRec40A { int a; };

namespace DirtySDK {
void ProtoHttpDestroy(int proto);
}

class HttpManager {
public:
    int proto;  // +0x00
    char pad4[0x50];
    std::vector<OnlineRec40A> recs;  // +0x54
    void Shutdown();
};

// FUNCTION: 0x00490C20
void HttpManager::Shutdown()
{
    recs._Tidy(0);
    if (proto != 0) {
        DirtySDK::ProtoHttpDestroy(proto);
        proto = 0;
    }
}
