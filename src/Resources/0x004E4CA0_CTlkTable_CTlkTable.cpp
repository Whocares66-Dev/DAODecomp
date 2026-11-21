namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
template<class T> class vector {
public:
    int pad0;
    T* volatile first;
    T* volatile last;
    T* end;
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

void __cdecl operator_delete(void* p);

struct TlkFile {
    int unk0;
    int unk4;
    std::wstring text;
};


namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

class CTlkTable : public Messages::MessageObserver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CTlkTable();

    struct TlkEntry { TlkFile* file; int unk4; int unk8; };
    static TlkEntry s_defaultEntry;
    int pad1C[2];
    std::vector<TlkEntry> entries;
};

__forceinline static int VecSize(std::vector<CTlkTable::TlkEntry>* v) { CTlkTable::TlkEntry* first = v->first; return first == 0 ? 0 : ((char*)v->last - (char*)first) / 12; }

// FUNCTION: 0x004E4CA0
CTlkTable::~CTlkTable()
{
    std::vector<TlkEntry>* v = &entries;
    for (unsigned i = 0; i < VecSize(v); ++i) {
        TlkFile* p = (i < VecSize(v) ? v->first[i] : s_defaultEntry).file;
        if (p != 0) {
            p->text.~wstring();
            operator_delete(p);
        }
    }
}

