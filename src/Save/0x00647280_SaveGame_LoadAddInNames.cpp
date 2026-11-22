// Candidate for 0x00647280 SaveGame::LoadAddInNames.

namespace std {
class wstring {
public:
    int proxy;
    wchar_t buf[8];
    unsigned int mySize;
    unsigned int myRes;
    unsigned int size() const { return mySize; }
    wstring();
    wstring(const wstring& s);
    ~wstring();
    wstring& operator=(const wstring& s);
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    bool operator==(unsigned short* text);
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

namespace Gff4 {
class TemplateView {
public:
    struct Field { int a; unsigned int flags; __forceinline unsigned char GetFlags() const { return (unsigned char)(flags >> 30); } };
    Field* FindFieldById(unsigned int id);
};
class StructReader;
class ListReader {
public:
    unsigned int dataPtr;
    unsigned int image;
    unsigned int unk8;
    unsigned int unkC;
    StructReader GetStructElement(unsigned int index);
    std::wstring GetElement(unsigned int index);
};
class StructReader {
public:
    unsigned int a, b, c, dataPtr;
    TemplateView* GetTemplateView(void* out);
    void* ReadListById(void* out, unsigned int id);
    void* GetListReaderById(void* out, unsigned int id);
    std::wstring ReadWStringById(unsigned int id, std::wstring& def);
};
struct ImageView {
    unsigned char* image;
    unsigned int size;
    __forceinline void Init(unsigned char* buffer, unsigned int length) { image = buffer; size = length; }
    void* GetRootStructReader(void* out);
};
}

class AddInInfo {
public:
    std::wstring name;
    std::wstring text;
    int pad[2];
    int flag;
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* At(unsigned int index);
};
}

namespace std {
template<class T> class vector : public ECBase::ECDynArray<T> {
public:
    void resize(unsigned int n);
};
}

class ClientOptionsData {
public:
    char pad[0x118];
    void* GetAddress_0xC();
};
class CClientOptions {
public:
    char pad[0x118];
};
extern CClientOptions* g_ClientOptions;

class Stub {
public:
    std::wstring* GetAddress_0xC();
};

class SaveGame {
public:
    __int64 beginSaveClock;
    unsigned char* fileBuffer;
    unsigned int fileSize;
    bool LoadAddInNames(std::vector<AddInInfo>* addIns);
};

// FUNCTION: 0x00647280
bool SaveGame::LoadAddInNames(std::vector<AddInInfo>* addIns)
{
    union {
        struct { unsigned int count, offset; Gff4::ImageView img; };
        Gff4::ListReader oldList;
    };
    img.Init(fileBuffer, fileSize);
    std::wstring lang0(*((Stub*)((char*)g_ClientOptions + 0x118))->GetAddress_0xC());
    lang0 = ((String*)&lang0)->ToLowerAscii();
    ECBase::ECString& lang = (ECBase::ECString&)lang0;
    unsigned int id;
    if (lang == (unsigned short*)L"fr-fr") id = 0x4026;
    else if (lang == (unsigned short*)L"it-it") id = 0x4027;
    else if (lang == (unsigned short*)L"de-de") id = 0x4028;
    else if (lang == (unsigned short*)L"es-es") id = 0x4029;
    else if (lang == (unsigned short*)L"pl-pl") id = 0x402a;
    else if (lang == (unsigned short*)L"ru-ru") id = 0x402b;
    else if (lang == (unsigned short*)L"pseudo") id = 0x402c;
    else if (lang == (unsigned short*)L"cs-cz") id = 0x402d;
    else id = (lang == (unsigned short*)L"hu-hu" ? 9 : 0) + 0x4025;

    if (img.image != 0 && img.size > 0x1c
        && ((unsigned int*)img.image)[0] == 0x20464647
        && ((unsigned int*)img.image)[1] == 0x302e3456) {
        struct {
            union {
                struct { int a, b, c, d; } tmpView;
                Gff4::ListReader list;
            };
            Gff4::StructReader root;
        } readers;
        img.GetRootStructReader(&readers.root);
        if (readers.root.dataPtr != 0) {
            Gff4::TemplateView::Field* f = readers.root.GetTemplateView(&readers.tmpView)->FindFieldById(0x3e86);
            if ((f->GetFlags() & 1) != 0) {
                readers.root.ReadListById(&readers.list, 0x3e86);
                if (readers.list.dataPtr != 0) {
                    count = *(unsigned int*)readers.list.dataPtr;
                    addIns->resize(count);
                    for (unsigned int i = 0; i < count; i++) {
                        addIns->At(i)->name = readers.list.GetStructElement(i).ReadWStringById(0x4024, std::wstring());
                        addIns->At(i)->text = readers.list.GetStructElement(i).ReadWStringById(id, std::wstring());
                        if (addIns->At(i)->text.size() == 0)
                            addIns->At(i)->text = addIns->At(i)->name;
                    }
                    return true;
                }
            } else {
                readers.root.GetListReaderById(&oldList, 0x3e86);
                if (oldList.dataPtr != 0 && oldList.image != 0xffffffff) {
                    unsigned int count = *(unsigned int*)(oldList.image + oldList.dataPtr);
                    addIns->resize(count);
                    for (unsigned int i = 0; i < count; i++) {
                        addIns->At(i)->text = oldList.GetElement(i);
                        addIns->At(i)->name = oldList.GetElement(i);
                    }
                    return true;
                }
            }
        }
    }
    return false;
}
