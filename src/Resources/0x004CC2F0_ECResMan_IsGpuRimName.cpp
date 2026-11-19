namespace std {
class wstring {
public:
    int unk0[7];
    ~wstring();
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    int Find(const wchar_t* s, int pos);
};
}

class String {
public:
    ECBase::ECString ToLowerAscii();
};

class ECResMan {
public:
    static bool IsGpuRimName(void* name);
};

// FUNCTION: 0x004CC2F0
bool ECResMan::IsGpuRimName(void* name)
{
    return ((String*)name)->ToLowerAscii().Find(L".gpu.rim", 0) != -1;
}
