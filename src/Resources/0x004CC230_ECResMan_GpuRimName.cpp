// Candidate for 0x004CC230 ECResMan::GpuRimName.

namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
    unsigned find_first_of(const wchar_t* s, unsigned pos);
    unsigned rfind(wchar_t c);
    wstring substr(unsigned pos, unsigned len) const;
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    void Insert(const wchar_t* text, unsigned pos);
    void Assign(const wchar_t* text);
};
}

class ECResMan {
public:
    static void GpuRimName(void* name);
};

// FUNCTION: 0x004CC230
void ECResMan::GpuRimName(void* name)
{
    std::wstring* s = (std::wstring*)name;
    int idx = s->find_first_of(L"\\:", 0xffffffff);
    if (idx >= 0) {
        *s = s->substr(idx + 1, 0xffffffff);
    }
    unsigned dot = s->rfind(L'.');
    if ((int)dot >= 0) {
        ((ECBase::ECString*)name)->Insert(L".gpu", dot);
        return;
    }
    ((ECBase::ECString*)name)->Assign(L"");
}
