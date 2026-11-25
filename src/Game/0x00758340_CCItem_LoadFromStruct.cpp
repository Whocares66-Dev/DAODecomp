#include <string>
#include <vector>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Gff4/Field.h"
#include "Gff4/BlockRef.h"
#include "CResRef.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CCObject.h"
#include "CCItem.h"
#include "SmartData/Attribute.h"
#include "CGameObject.h"







typedef ECBase::ECDynArray<SmartData::IntAttribute> PropertyArray;
typedef SmartData::Attribute<PropertyArray, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification> PropertyArrayAttribute;
typedef SmartData::Attribute<ECBase::ECDynArray<unsigned>, SmartData::NoMemberLookup,
                             SmartData::InternalStorage, SmartData::ObserverNotification> RuneSlotsAttribute;




extern CClientExoApp* g_clientExoApp;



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
int CCItem::LoadFromStruct(void* saveStruct)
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
        if (field && field->typeWord == 14) {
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
                            rune->wsD = name;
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
            g_clientExoApp->GetModule()->SetNamedSlot(&tagText, objectId);
        }
        return 1;
    }
    return 0;
}
