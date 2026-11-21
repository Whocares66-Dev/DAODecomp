// Copies the six live option groups to the saved options and optionally rebuilds video choices.

namespace SmartData {
class IAttribute {
public:
    virtual IAttribute* FindMember(unsigned int id);
    virtual ~IAttribute();
    virtual bool HasMember(unsigned int id);
    virtual void AddMember(unsigned int id, IAttribute* value);
    virtual void RemoveMember(unsigned int id);
    virtual bool SetMemberName(void* name, unsigned int id);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int id);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* out);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual void* GetTypeTag();
    virtual bool SetFromAttribute(IAttribute* value);
    IAttribute* GetMember(unsigned int id);
};

}
namespace Messages {
class MessageObserver {
public:
    virtual void* GetClassInfo();
    int pad4[6];
};
}
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public IAttribute {};


class MemberIterator {
public:
    void* owner;
    void* current;
    MemberIterator(void* owner);
    virtual ~MemberIterator();
    void MoveNext();
    bool IsValid();
    IAttribute* GetValue();
    void* GetName();
};

}

extern SmartData::SmartObject* DAT_00c32a30;
namespace std {
void __cdecl _Xout_of_range(const char*);
template<class T> class vector {
public:
    int unk0; T* first; T* last; T* end;
    __forceinline unsigned size() const { return first ? (unsigned)(last-first) : 0; }
    __forceinline T& at(unsigned i) {
        if(i>=size()) _Xout_of_range("invalid vector<T> subscript");
        return *(first+i);
    }
};
}
namespace Core {
template<class T> class Vector : public std::vector<T> {
public:
    __forceinline T* At(unsigned i) {
        if(first && size()>i) return &at(i);
        return &DAT_00c32a30;
    }
};
}
class CClientOptions {
public:
    char pad0[0x56c];
    Core::Vector<SmartData::SmartObject*> tabs;
    void BuildResolutionChoices();
    void CopyTabFrom(CClientOptions* source, unsigned group);
    void ApplyAudioOptions();
};

class Input { public: static void LoadKeyBindings(); };
// FUNCTION: 0x005E49C0
void CClientOptions::CopyTabFrom(CClientOptions* source, unsigned group)
{
    if (group <= 5) {
        {
            SmartData::SmartObject* e = *tabs.At(group);
            SmartData::MemberIterator it(static_cast<SmartData::IAttribute*>(e));
            if(it.IsValid()) {
                do {
                    SmartData::IAttribute* val = it.GetValue();
                    SmartData::SmartObject** slot = source->tabs.At(group);
                    void* name = it.GetName();
                    SmartData::IAttribute* sub = reinterpret_cast<SmartData::IAttribute*>(reinterpret_cast<char*>(*slot)+0x1c);
                    unsigned id = sub->GetMemberId(name);
                    SmartData::IAttribute* attr = sub->GetMember(id);
                    val->SetFromAttribute(attr);
                    it.MoveNext();
                } while(it.IsValid());
            }
        }
        if(group==3) ApplyAudioOptions();
        else if(group==4) BuildResolutionChoices();
        else if(group==2) Input::LoadKeyBindings();
    }
}
