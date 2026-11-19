#include <windows.h>

namespace std {
template<class K, class V>
struct map {
    void _Erase(void* node);
    int unk0;
    void* head;
    unsigned int size;
};
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace ECFileAccess {
class FileAccess {
public:
    virtual ~FileAccess();
    HANDLE handle;
};

class ImageTextInfo : public std::map<std::wstring, std::wstring> {
public:
    ~ImageTextInfo();
};

class JPGFileAccess : public FileAccess {
public:
    virtual ~JPGFileAccess();
    char pad0[0x48 - 0x08];
    unsigned char isDragonAgeImage;
    char pad1[0x4C - 0x49];
    ImageTextInfo imageText;
    char pad2[0x90 - 0x58];
    std::wstring name;
};
}

// FUNCTION: 0x00495990
ECFileAccess::JPGFileAccess::~JPGFileAccess()
{
    std::map<std::wstring, std::wstring>* m = &imageText;
    m->_Erase((void*)((int*)m->head)[1]);
    void* h = m->head;
    ((int*)h)[1] = (int)h;
    h = m->head;
    m->size = 0;
    *(void**)h = h;
    h = m->head;
    ((int*)h)[2] = (int)h;
}
