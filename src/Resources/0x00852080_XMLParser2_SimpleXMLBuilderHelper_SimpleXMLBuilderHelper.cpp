extern int DAT_00af046c;
extern int DAT_00af0458;
extern int DAT_00af0444;

struct Stub {
    void* ClearDword_0x0();
};

namespace ECFileAccess {
class FileAccess {
public:
    FileAccess(void* path, unsigned int access, unsigned int disposition, int accessHint);
    ~FileAccess();
    unsigned int Size();
    unsigned int Read(void* buf, unsigned int size, unsigned int count);
    int unk0;
    void* handle;
    int pad[16];
};
}

class Resources {
public:
    Resources() { ((Stub*)this)->ClearDword_0x0(); }
    ~Resources();
    static Resources Find(void* name, int type);
    Resources& operator=(const Resources& other);
    void Release();
    void* Data();
    int Size();
    void* ptr;
};

void* __cdecl operator_new(unsigned int size);

namespace XMLParser2 {
void* __cdecl CreateXMLParser(void* buffer, unsigned int length);

class SimpleXMLBuilderHelper {
public:
    virtual ~SimpleXMLBuilderHelper();
    virtual bool Parse();
    void* unk4;
    Resources unk8;
    void* unkC;
    SimpleXMLBuilderHelper(void* name, bool fromResources);
};
}

// FUNCTION: 0x00852080
XMLParser2::SimpleXMLBuilderHelper::SimpleXMLBuilderHelper(void* name, bool fromResources)
    : unk4(0)
{
    unkC = 0;
    if (fromResources == true) {
        unk8 = Resources::Find(name, DAT_00af046c);
        if (unk8.ptr != 0) {
            unkC = XMLParser2::CreateXMLParser(unk8.Data(), unk8.Size());
        }
    }
    else {
        ECFileAccess::FileAccess f(name, DAT_00af0444, DAT_00af0458, 2);
        if (f.handle != (void*)-1) {
            unsigned int sz = f.Size();
            unk4 = operator_new(sz);
            f.Read(unk4, 1, sz);
            if (unk4 != 0 && sz > 0) {
                unkC = XMLParser2::CreateXMLParser(unk4, sz);
            }
        }
    }
}
