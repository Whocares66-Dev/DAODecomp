// Candidate for 0x007AFBF0 PartyTactics::Load.

#include "SmartData/IAttribute.h"

namespace Gff4 {
class BlockRef {
public:
    int a;
    int pad[2];
    BlockRef GetStructField(unsigned int id);
    unsigned char GetUInt8(unsigned int id, const unsigned char& def);
    bool HasField(unsigned int id);
    void* GetStructFieldRef(void* out, unsigned int id);
    BlockRef* GetStructListField(BlockRef* out, unsigned int id);
    unsigned int GetListCount();
    void* GetStructListElement(void* out, unsigned int index);
    unsigned char GetListElementByte(int index);
};
}



class PartyTacticEntry;

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    void Resize(unsigned int n);
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& checked(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return checked(i);
        return s_default;
    }
};
}

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
class IndexedMemberLookup;
template<class T> class IndexedPointerMemberLookup;

template<class T, class A, class B, class C> class Attribute : public IAttribute {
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
    virtual void SetValue(T v);
    int pad[3];
    T Get();
};

template<class T, class A, class B, class C> class Attribute<ECBase::ECDynArray<T>, A, B, C> {
public:
    int pad[7];
    ECBase::ECDynArray<T>& Get();
};

class SmartObject {
public:
    int pad0[0x58 / 4];
};
}

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttr;

class PartyTactics : public SmartData::SmartObject {
public:
    unsigned int ownerId;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> enabled;
    SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*>, SmartData::IndexedPointerMemberLookup<PartyTacticEntry>, SmartData::InternalStorage, SmartData::ObserverNotification> tacticsList;
    SmartData::Attribute<ECBase::ECDynArray<IntAttr>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> presetIdList;
    ECBase::ECDynArray<ECBase::ECDynArray<PartyTacticEntry*> > customPresets;
    IntAttr numCustomSlots;
    IntAttr presetIndex;
    IntAttr presetType;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> dirty;

    void ReadEntriesFromSave(Gff4::BlockRef* saveBlock, ECBase::ECDynArray<PartyTacticEntry*>* entryVector);
    void Load(Gff4::BlockRef* root);
};

// FUNCTION: 0x007AFBF0
void PartyTactics::Load(Gff4::BlockRef* root)
{
    if (root->a != 0) {
        Gff4::BlockRef a = root->GetStructField(0x41b6);
        if (a.a != 0) {
            {
                const int zero = 0;
                enabled.SetValue(a.GetUInt8(0x41b7, reinterpret_cast<const unsigned char&>(zero)) != 0);
            }
            if (a.HasField(0x41c0)) {
                dirty.SetValue(a.GetUInt8(0x41c0, (unsigned char)dirty.Get()) != 0);

                presetType.SetValue(a.GetUInt8(0x41c1, (unsigned char)presetType.Get()));

                presetIndex.SetValue(a.GetUInt8(0x41c2, (unsigned char)presetIndex.Get()));


                Gff4::BlockRef L;
                a.GetStructFieldRef(&L, 0x41c3);
                if (L.a != 0) {
                    unsigned int count = L.GetListCount();
                    ECBase::ECDynArray<IntAttr>* ids =
                        &presetIdList.Get();
                    ids->Resize(count);
                    unsigned int i = 0;
                    if (count > 0) {
                    do {
                        (*ids)[i].SetValue(L.GetListElementByte(i));
                    } while (++i < count);
                    }
                }


                Gff4::BlockRef list;
                a.GetStructListField(&list, 0x41c4);
                if (list.a != 0) {
                    unsigned int cnt = (customPresets.first == 0) ? 0 : (unsigned int)(customPresets.last - customPresets.first);
                    unsigned int lc = list.GetListCount();
                    if (cnt < lc) {
                        cnt = (customPresets.first == 0) ? 0 : (unsigned int)(customPresets.last - customPresets.first);
                    } else {
                        cnt = list.GetListCount();
                    }
                    unsigned int k = 0;
                    if (cnt > 0) {
                        do {

                            Gff4::BlockRef tmp;
                            list.GetStructListElement(&tmp, k);
                            if (tmp.a != 0) {
                                ReadEntriesFromSave(&tmp, &customPresets[k]);
                            }
                        } while (++k < cnt);
                    }
                }
            }
            ReadEntriesFromSave(&a, &tacticsList.Get());
        }
    }
}









