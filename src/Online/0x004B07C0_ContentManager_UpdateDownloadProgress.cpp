namespace ECBase { class ECString; }
inline void* operator new(unsigned, void* p) { return p; }
inline void operator delete(void*, void*) {}
namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class T> class IndexedPointerMemberLookup;
template<class T, class Lookup, class Storage, class Notification> class Attribute;
template<class T, class Lookup, class Storage, class Notification>
class Attribute {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void NotifyObservers();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20();
    virtual void Set(int x);
    T* GetAddress_0xC();
};
}
class PRCDownloadingContent {
public:
    PRCDownloadingContent(ECBase::ECString* contentId, int status, int percent, int requestId);
    char punkD0[0x68];
    SmartData::Attribute<unsigned, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk68;
    char pad1[0xd0 - 0x68 - 4];
    SmartData::Attribute<unsigned, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unkD0;
    char pad2[0x108 - 0xd0 - 4];
    SmartData::Attribute<unsigned, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk108;
    char pad3[0x118 - 0x108 - 4];
    SmartData::Attribute<unsigned, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk118;
    char pad4[0x260 - 0x118 - 4];
    char unk260;
};

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std { template<class T> class vector { public: void push_back(const T&); }; }
namespace ECBase {
class ECString;
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline void push_back(T const& v) {
        ((std::vector<unsigned>*)this)->push_back((const unsigned&)v);
    }
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& checked(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return checked(i);
        return s_default;
    }
    static T s_default;
};
}

class EclipseGame {
public:
    static EclipseGame* Get();
};

void* operator_new(unsigned int size);

class ContentManager {
public:
    int punkD0[0xa4 / 4];
    SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>, SmartData::IndexedPointerMemberLookup<PRCDownloadingContent*>, SmartData::InternalStorage, SmartData::ObserverNotification> field_0xA4;
    int FindDownloadingContent(ECBase::ECString* contentId);
    bool FillDownloadingContentFromOffer(ECBase::ECString* contentId, PRCDownloadingContent* content);
    bool CopyAddInItemToDownloadingContent(const ECBase::ECString& contentId, PRCDownloadingContent* content);
    void MarkProgressDirty();
    void Refresh(char a, char b);
    int UpdateDownloadProgress(ECBase::ECString* contentId, int status, int percent, int requestId, bool update, bool refresh);
};

// FUNCTION: 0x004B07C0
int ContentManager::UpdateDownloadProgress(ECBase::ECString* contentId, int status, int percent, int requestId, bool update, bool refresh)
{
    ECBase::ECDynArray<PRCDownloadingContent*>* v = field_0xA4.GetAddress_0xC();
    ECBase::ECString* id = contentId;
    int idx = FindDownloadingContent(id);
    if (idx == -1) {
        contentId = (ECBase::ECString*)new PRCDownloadingContent(id, status, percent, requestId);
        v->push_back((PRCDownloadingContent*)contentId);
        idx = v->size() - 1;
        FillDownloadingContentFromOffer(id, (*v)[idx]);
        if ((*v)[idx]->unk260 == 0)
            CopyAddInItemToDownloadingContent(*id, (*v)[idx]);
    }
    if (update) {
        (*v)[idx]->unk108.Set(status);
        (*v)[idx]->unk118.Set(percent);
        (*v)[idx]->unkD0.Set(requestId);
        *(*v)[idx]->unk68.GetAddress_0xC() |= 2;
        (*v)[idx]->unk68.NotifyObservers();
        MarkProgressDirty();
    }
    field_0xA4.NotifyObservers();
    if (refresh) {
        if (EclipseGame::Get() != 0)
            Refresh(0, 1);
        MarkProgressDirty();
    }
    return idx;
}
