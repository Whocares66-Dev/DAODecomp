#include "CGameObject.h"
namespace std {
class wstring {
public:
    int pad0;
    union {
        const wchar_t* ptr;
        wchar_t buf[8];
    } storage;
    int pad1;
    unsigned capacity;
    wstring();
    wstring(const wstring& source);
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T> class vector {
public:
    void push_back(T value);
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString(const std::wstring& s);
    std::wstring Left(int n);
    bool operator==(const ECString& other);
};

template<class T> class ECDynArray {
public:
    static T s_default;
    T* first;
    T* last;
    inline unsigned Size() const {
        return first == 0 ? 0 : (unsigned)(((int)last - (int)first) / 0x88);
    }
};
template<class T> T ECDynArray<T>::s_default;
}

class CCObject : public CGameObject {
public:
    virtual void vf74(); virtual void vf78(); virtual void vf7C(); virtual void vf80();
    virtual void vf84(); virtual void vf88(); virtual void vf8C(); virtual void vf90();
    virtual void vf94(); virtual void vf98(); virtual void vf9C(); virtual int GetArea();
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CCModule {
public:
    struct TagIndexEntry {
        std::wstring name;
        int pad[(0x84 - 0x1c) / 4];
        int id84;
    };
    char pad0[0x19c];
    ECBase::ECDynArray<TagIndexEntry> tagIndex;
    unsigned FindTagIndex(const wchar_t* tag);
    void GetObjectsInAreaByTag(ECBase::ECString* tag, int typeId, std::vector<void*>* out);
};

// FUNCTION: 0x00601860
void CCModule::GetObjectsInAreaByTag(ECBase::ECString* tag, int typeId, std::vector<void*>* out)
{
    ECBase::ECString* savedTag = tag;
    std::vector<void*>* savedOut = out;
    std::wstring s = savedTag->Left(0x40);
    const wchar_t* str = s.storage.ptr;
    if (s.capacity < 8) str = s.storage.buf;
    unsigned i = FindTagIndex(str);
    int off = i * 0x88;
    while (i < tagIndex.Size() && ((ECBase::ECString&)std::wstring((i < tagIndex.Size() ?
            (TagIndexEntry*)((char*)tagIndex.first + off) : &ECBase::ECDynArray<TagIndexEntry>::s_default)->name)) == *tag) {
        TagIndexEntry* e = (i < tagIndex.Size()) ?
            (TagIndexEntry*)((char*)tagIndex.first + off) : &ECBase::ECDynArray<TagIndexEntry>::s_default;
        CCObject* obj = g_clientExoApp->GetObjectById(e->id84);
        if (obj && obj->GetArea() == typeId) {
            TagIndexEntry* e2 = (i < tagIndex.Size()) ?
                (TagIndexEntry*)((char*)tagIndex.first + off) : &ECBase::ECDynArray<TagIndexEntry>::s_default;
            out->push_back(&e2->id84);
        }
        ++i;
        off += 0x88;
    }
}
