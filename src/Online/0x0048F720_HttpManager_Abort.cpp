// Candidate for 0x0048F720 HttpManager::Abort.

namespace DirtySDK {
void ProtoHttpAbort(int proto);
}

class HttpManager {
public:
    int proto;  // +0x00
    void Abort();
};

// FUNCTION: 0x0048F720
void HttpManager::Abort()
{
    if (proto != 0) {
        DirtySDK::ProtoHttpAbort(proto);
    }
}
