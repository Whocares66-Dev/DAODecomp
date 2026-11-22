#include "SmartData/IAttribute.h"
#include <vector>

class CodexGroup;
namespace std {
template<> vector<CodexGroup*>::size_type vector<CodexGroup*>::size() const;
}

namespace ECBase {
template<class T> struct ECDynArray : public std::vector<T> {
    static T s_default;
    unsigned count() const { return this->_Myfirst == 0 ? 0 : (unsigned)(this->_Mylast - this->_Myfirst); }
    T& checked(unsigned i) {
        if (!(i < count())) _invalid_parameter_noinfo();
        return *(this->_Myfirst + i);
    }
    T& operator[](unsigned i) {
        if (i < this->count())
            return checked(i);
        return s_default;
    }
};
}

namespace SmartData {
template<class T> class Attribute : public IAttribute {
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
    int unk4;
    int unk8;
    T value;
    T* GetAddress_0xC();
    T Get();
};
}

class CodexGroup {
public:
    int pad0[0x8c / 4];
    SmartData::Attribute<bool> updated;
    void RefreshUpdated();
};

class Journal {
public:
    int pad0[0xbc / 4];
    SmartData::Attribute<ECBase::ECDynArray<CodexGroup*> > codexGroups;
    int padD8[0x20 / 4];
    SmartData::Attribute<bool> codexUpdated;
    void RefreshCodexUpdated();
};

// FUNCTION: 0x006ED6C0
void Journal::RefreshCodexUpdated()
{
    bool flag = false;
    ECBase::ECDynArray<CodexGroup*>* groups = codexGroups.GetAddress_0xC();
    unsigned i = 0;
    unsigned count = (unsigned)groups->size();
    if (count > 0) {
        do {
            (*groups)[i]->RefreshUpdated();
            bool b = (*groups)[i]->updated.Get();
            if (b != 0) {
                flag = true;
            }
            i = i + 1;
            count = (unsigned)groups->size();
        } while (i < count);
    }
    *codexUpdated.GetAddress_0xC() = flag;
    codexUpdated.NotifyObservers();
}
