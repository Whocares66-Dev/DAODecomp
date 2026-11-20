namespace std {
class wstring {
public:
    wstring();
    ~wstring() throw();
    wstring& operator=(const wstring& other);
    int unk[7];
};

template<class T>
class vector {
public:
    void push_back(const T& v);
    int unk[4];
};
}

class DADM : public std::wstring {
public:
    class MessageEntry {
    public:
        MessageEntry();
        int requestId;       // +0
        std::wstring s1;     // +4
        std::wstring s2;     // +0x20
        std::wstring s3;     // +0x3c
        int kind;            // +0x58
    };

    void* AddMessageEntry(int requestId, std::wstring* s1, std::wstring* s2, std::wstring* s3, int kind);
    int pad0[(0x19c - 0x1c) / 4];
    std::vector<unsigned> listD;  // +0x19c
};

static __forceinline DADM::MessageEntry* NewEntry()
{
    return new DADM::MessageEntry();
}

// FUNCTION: 0x004A78A0
void* DADM::AddMessageEntry(int requestId, std::wstring* s1, std::wstring* s2, std::wstring* s3, int kind)
{
    DADM::MessageEntry* entry;
    {
        entry = NewEntry();
    }
    {
        unsigned id = (unsigned)entry;
        entry->requestId = requestId;
        entry->s1 = *s1;
        entry->s2 = *s2;
        entry->s3 = *s3;
        entry->kind = kind;
        listD.push_back(id);
    }
    return entry;
}
