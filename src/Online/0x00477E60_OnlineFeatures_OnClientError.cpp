// Candidate for 0x00477E60 OnlineFeatures::OnClientError. Check: python tools/daocheck.py <this file>

namespace std {
    class wstring {
    public:
        ~wstring();
    };
}

class SmartBase {
public:
    int pad0;
};

class OnlineFeaturesIface {
public:
    void OnClientError(int code, int a, int b);
};

class OnlineFeatures : public SmartBase, public OnlineFeaturesIface {
public:
    void* GetFeslErrorText(void* out, int code, int count, void* entries);
};

// FUNCTION: 0x00477E60
void OnlineFeaturesIface::OnClientError(int code, int a, int b)
{
    char buf[28];
    if (a != 0) {
        OnlineFeatures* self = (OnlineFeatures*)((char*)this - 4);
        self->GetFeslErrorText(buf, a, 0, 0);
        ((std::wstring*)buf)->~wstring();
    }
}
