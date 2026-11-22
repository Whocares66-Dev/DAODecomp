#include "CGameObject.h"

namespace std {
struct wstring {
    int allocator;
    wchar_t buffer[8];  // Inline storage or a heap pointer, depending on capacity.
    unsigned size, capacity;

    wstring(const char*);
    ~wstring();
    wstring& operator=(const wstring&);
};

template<class T> struct vector {
    int proxy;
    T *first, *last, *end;
    void resize(unsigned count, T value);
    void ReserveIfLarger(unsigned count);
};
}

namespace ECBase {
struct ECString : std::wstring {
    __forceinline ECString(const char* text) : std::wstring(text) {}
    using std::wstring::operator=;
};

template<class T> struct ECDynArray : std::vector<T> {
    void Clear(bool release);
    void VectorClear(bool release);
    void VectorReserveIfLarger(unsigned count);
    T* VectorAt(unsigned index);
};
}

namespace SmartData {
typedef Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> IntAttribute;
typedef Attribute<unsigned, NoMemberLookup, InternalStorage, ObserverNotification> UIntAttribute;
typedef Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> BoolAttribute;

template<class T>
class Attribute<ECBase::ECDynArray<T>, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void NotifyObservers();
    ECBase::ECDynArray<T>* GetAddress_0xC();
    int pad4[2];
    ECBase::ECDynArray<T> value;
};
}

typedef ECBase::ECDynArray<SmartData::IntAttribute> PropertyArray;
typedef SmartData::Attribute<PropertyArray, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification> PropertyArrayAttribute;
typedef SmartData::Attribute<ECBase::ECDynArray<unsigned>, SmartData::NoMemberLookup,
                             SmartData::InternalStorage, SmartData::ObserverNotification> RuneSlotsAttribute;

namespace Gff4 {
class Block;
struct Field {
    unsigned id;
    unsigned type : 16;
    unsigned flags : 16;
};
struct BlockRef {
    Block* block;
    unsigned unk4, offset;
    bool HasField(unsigned id);
    bool IsFieldUnset(unsigned id);
    Field* GetField(unsigned id);
    unsigned GetRawDword(unsigned id, unsigned* defaultValue);
    unsigned char GetUInt8(unsigned id, unsigned char* defaultValue);
    BlockRef* GetStructFieldRef(BlockRef* out, unsigned id);
    unsigned GetListCount();
    unsigned GetListElementDword(int index);
    std::wstring GetListElementString(int index);
};
}

class CResRef {
    char data[65];
public:
    CResRef(const std::wstring* name);
};

class CCModule {
public:
    void SetNamedSlot(const ECBase::ECString* tag, int objectId);
};
class CClientExoApp {
public:
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;

class CCObject : public CGameObject {
public:
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual int LoadFromStruct(Gff4::BlockRef* source);
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual void vf19C();
    virtual void vf1A0();
    virtual void vf1A4();
    virtual void vf1A8();
    virtual void vf1AC();
    virtual void vf1B0();
    virtual void vf1B4();
    virtual void vf1B8();
    virtual void vf1BC();
    virtual void vf1C0();
    virtual void vf1C4();
    virtual void vf1C8();

    char pad18[0xb8 - 0x18];
    ECBase::ECString tag;
    char padD4[0x220 - 0xd4];
    ECBase::ECString templateName;
    char pad23C[0x440 - 0x23c];
};

class CCItem : public CCObject {
public:
    virtual void SetStackSize(int size);
    virtual int LoadFromStruct(Gff4::BlockRef* source);
    void SetDamaged(int value);
    void SetAbilityId(unsigned id);
    void SetIrremovable(int value);
    void SetIndestructible(int value);
    void SetMaterialType(int material);
    bool AddProperty(int propertyId, int power, unsigned effectId, unsigned vfxId);
    static CCItem* CreateFromTemplate(const CResRef&, const ECBase::ECString&);

    char pad440[0x46c - 0x440];
    unsigned char heraldry;
    char pad46D[0x4b0 - 0x46d];
    unsigned char droppable, stealable;
    char pad4B2[0x4bc - 0x4b2];
    RuneSlotsAttribute runeSlots;
    char pad4D8[0x5a8 - 0x4d8];
    SmartData::IntAttribute cost;
    unsigned baseCost;
    char pad5BC[0x5e0 - 0x5bc];
    SmartData::IntAttribute damaged, stackSize;
    char pad600[0x650 - 0x600];
    SmartData::BoolAttribute infiniteStock;
    SmartData::UIntAttribute abilityId;
    SmartData::IntAttribute recipeId;
    PropertyArrayAttribute properties, propertyPowers;
    ECBase::ECDynArray<unsigned> propertyEffectIds, propertyVfxIds;
    unsigned currentVfxPropertyId, currentVfxPower;
};

__forceinline unsigned ReadDword(Gff4::BlockRef* source, unsigned id, unsigned initial, unsigned& storage)
{
    storage = initial;
    return source->GetRawDword(id, &storage);
}

__forceinline unsigned ReadByte(Gff4::BlockRef* source, unsigned id, unsigned initial, unsigned& storage)
{
    storage = initial;
    unsigned char* byte = reinterpret_cast<unsigned char*>(&storage);
    *byte = source->GetUInt8(id, byte) != 0;
    return storage;
}

__forceinline CResRef MakeResRef(const std::wstring* name)
{
    return CResRef(name);
}

// FUNCTION: 0x00758340
int CCItem::LoadFromStruct(Gff4::BlockRef* source)
{
    struct {
        unsigned word;
        unsigned short pad4;  // Spacing between the two address-taken defaults in the frame.
        unsigned char pad6;
        unsigned char byte;
    } defaults;
    struct {
        Gff4::BlockRef properties, runes, powers, vfx, effects;
    } lists;

    if (source->block) {
        CCObject::LoadFromStruct(source);
        defaults.byte = droppable;
        droppable = source->GetUInt8(0x3f60, &defaults.byte) != 0;
        if (source->HasField(0x3f67)) {
            defaults.byte = stealable;
            stealable = source->GetUInt8(0x3f67, &defaults.byte) != 0;
        }
        {
            unsigned oldSize = stackSize.Get();
            SetStackSize(source->GetRawDword(0x3ea, &oldSize));
        }
        if (source->HasField(0x3f61)) {
            defaults.byte = static_cast<unsigned char>(damaged.Get());
            SetDamaged(source->GetUInt8(0x3f61, &defaults.byte));
        }

        if (source->HasField(0x3f3)) {
            {
                unsigned oldAbility = abilityId.Get();
                SetAbilityId(source->GetRawDword(0x3f3, &oldAbility));
            }
            source->GetStructFieldRef(&lists.properties, 0x3f5);
            source->GetStructFieldRef(&lists.powers, 0x3f6);
            source->GetStructFieldRef(&lists.effects, 0x3f7);
            source->GetStructFieldRef(&lists.vfx, 0x3fa);
            if (lists.properties.block && lists.powers.block) {
                PropertyArray* ids = properties.GetAddress_0xC();
                ids->Clear(false);
                properties.NotifyObservers();
                PropertyArray* powers = propertyPowers.GetAddress_0xC();
                powers->Clear(false);
                propertyPowers.NotifyObservers();
                propertyEffectIds.VectorClear(false);
                propertyVfxIds.VectorClear(false);

                unsigned count = lists.properties.GetListCount();
                ids->ReserveIfLarger(count);
                powers->ReserveIfLarger(count);
                propertyEffectIds.VectorReserveIfLarger(count);
                propertyVfxIds.VectorReserveIfLarger(count);
                for (unsigned i = 0; i < lists.properties.GetListCount(); ++i) {
                    unsigned property = lists.properties.GetListElementDword(i);
                    defaults.word = lists.powers.GetListElementDword(i);
                    unsigned effect = lists.effects.GetListElementDword(i);
                    unsigned vfx = lists.vfx.GetListElementDword(i);
                    AddProperty(property, defaults.word, effect, vfx);
                }
            }
        }

        if (source->HasField(0x3f69) && !source->IsFieldUnset(0x3f69)) {
            currentVfxPropertyId = source->GetRawDword(0x3f69, &currentVfxPropertyId);
        }
        if (source->HasField(0x3f6a) && !source->IsFieldUnset(0x3f6a)) {
            currentVfxPower = source->GetRawDword(0x3f6a, &currentVfxPower);
        }
        recipeId.vf54(ReadDword(source, 0x3fc, recipeId.Get(), defaults.word));
        if (source->HasField(0x3fd)) {
            baseCost = ReadDword(source, 0x3fd, baseCost, defaults.word);
        }
        cost.vf54(ReadDword(source, 0x3e9, cost.Get(), defaults.word));

        if (source->HasField(0x3f64)) {
            SetIrremovable(ReadByte(source, 0x3f64, 0, defaults.word));
        }
        if (source->HasField(0x3f65)) {
            SetIndestructible(ReadByte(source, 0x3f65, 0, defaults.word));
        }
        if (source->HasField(0x3f66)) {
            SetMaterialType(ReadDword(source, 0x3f66, 0, defaults.word));
        }
        if (source->HasField(0x3f68) && !source->IsFieldUnset(0x3f68)) {
            infiniteStock.vf54(ReadByte(source, 0x3f68, 0, defaults.word));
        }
        if (source->HasField(0x3f6d) && !source->IsFieldUnset(0x3f6d)) {
            defaults.word = 0;
            heraldry = source->GetUInt8(0x3f6d, reinterpret_cast<unsigned char*>(&defaults.word));
        }

        Gff4::Field* field = source->GetField(0x3fb);
        if (field && field->type == 14) {
            source->GetStructFieldRef(&lists.runes, 0x3fb);
            if (lists.runes.block) {
                unsigned count = lists.runes.GetListCount();
                ECBase::ECDynArray<unsigned>* slots = runeSlots.GetAddress_0xC();
                unsigned size;
                if (!slots->first) {
                    size = 0;
                } else {
                    size = slots->last - slots->first;
                }
                if (count > size) {
                    slots->resize(count, -1);
                }
                for (unsigned i = 0; i < count; ++i) {
                    std::wstring name = lists.runes.GetListElementString(i);
                    if (name.size) {
                        CCItem* rune = CreateFromTemplate(MakeResRef(&name), ECBase::ECString(""));
                        if (rune) {
                            rune->templateName = name;
                            int runeId = rune->CGameObject_data.Get();
                            *slots->VectorAt(i) = runeId;
                        }
                    }
                }
                runeSlots.NotifyObservers();
            }
        }

        if (g_clientExoApp->GetModule()) {
            int objectId = CGameObject_data.Get();
            g_clientExoApp->GetModule()->SetNamedSlot(&tag, objectId);
        }
        return 1;
    }
    return 0;
}
