#include "SmartData/IAttribute.h"
#include <vector>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
class ECString {
public:
    int unk0[8];
    bool operator==(const ECString& other);
};

struct AddInRecord {
    int pad0[0x1c / 4];
    ECString unk1C;
    char pad3C[0x15d - 0x3c];
    bool unk15D;
    bool unk15E;
    bool unk15F;
    bool unk160;
    char pad161[0x174 - 0x161];
    bool unk174;
    char pad175[0x2a4 - 0x175];
};
}

namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class T> class IndexedPointerMemberLookup;

template<class T, class Lookup, class Storage, class Notification>
class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void Set(T value);
    T* Get();
};
typedef Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> AttrBool;
}

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification> AttrString;

class PRCInstalledContent {
public:
    char pad0[0x78];
    SmartData::AttrBool unk78;
    char pad7C[0xf8 - 0x7c];
    AttrString unkF8;
    char padFC[0x120 - 0xfc];
    SmartData::AttrBool unk120;
    char pad124[12];
    SmartData::AttrBool unk130;
    char pad134[12];
    SmartData::AttrBool unk140;
    char pad144[12];
    SmartData::AttrBool unk150;
    char pad154[0x2dc - 0x154];

    PRCInstalledContent(ECBase::AddInRecord& record);
};

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 static T s_default;
 unsigned int GetCount();
 void RemoveAt(unsigned int);
 __forceinline T* At(unsigned i) {
   if (this->_Myfirst != 0) {
     if (i < this->size()) return &std::vector<T>::operator[](i);
   }
   return &s_default;
 }
 __forceinline T& operator[](unsigned i) { return *At(i); }
};
template<class T> class ECDynArray<T*> : public std::vector<unsigned int> {
public:
 static T* s_default;
 void RemoveAt(unsigned int);
 __forceinline T** At(unsigned i) {
   if (this->_Myfirst != 0) {
     if (i < this->size()) return (T**)&std::vector<unsigned int>::operator[](i);
   }
   return &s_default;
 }
 __forceinline T*& operator[](unsigned i) { return *At(i); }
};

}
class EclipseGame {
public:
    static EclipseGame* Get();
    ECBase::ECDynArray<ECBase::AddInRecord>* GetAddInManager();
};

typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>,
    SmartData::IndexedPointerMemberLookup<PRCInstalledContent*>,
    SmartData::InternalStorage, SmartData::ObserverNotification> AttrInstalled;

class ContentManager {
public:
    char pad0[0x88];
    AttrInstalled field_0x88;

    void MarkStatusDirty();
    void UpdateInstalledContentList();
};

// FUNCTION: 0x004B0120
void ContentManager::UpdateInstalledContentList()
{
    bool added = false;
    bool removed = false;
    ECBase::ECDynArray<ECBase::AddInRecord>* records =
        EclipseGame::Get()->GetAddInManager();
    ECBase::ECDynArray<PRCInstalledContent*>* list = field_0x88.Get();

    for (unsigned int i = 0; i < records->GetCount(); ++i) {
        unsigned int j = 0;
        for (; j < list->size(); ++j) {
            if (*(*list)[j]->unkF8.Get() == (*records)[i].unk1C) {
                SmartData::AttrBool* attr = &(*list)[j]->unk120;
                attr->Set((*records)[i].unk15D);
                attr = &(*list)[j]->unk130;
                attr->Set((*records)[i].unk160);
                attr = &(*list)[j]->unk140;
                attr->Set((*records)[i].unk15E);
                attr = &(*list)[j]->unk150;
                attr->Set((*records)[i].unk15F);
                goto nextRecord;
            }
        }
        {
            PRCInstalledContent* content = new PRCInstalledContent((*records)[i]);
            list->push_back((unsigned int&)content);
            added = true;
        }
    nextRecord:;
    }

    for (int i = (int)list->size() - 1; i >= 0; --i) {
        unsigned int j = 0;
        for (; j < records->GetCount(); ++j) {
            if (*(*list)[i]->unkF8.Get() == (*records)[j].unk1C) {
                SmartData::AttrBool* attr = &(*list)[i]->unk78;
                attr->Set((*records)[j].unk174);
                goto nextInstalled;
            }
        }
        list->RemoveAt(i);
        removed = true;
    nextInstalled:;
    }

    field_0x88.NotifyObservers();
    if (added || removed) MarkStatusDirty();
}
