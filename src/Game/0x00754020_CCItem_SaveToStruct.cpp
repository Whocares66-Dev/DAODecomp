#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
    template<class T> class vector {
        public:
        int unk0;
        T* first;
        T* last;
        T* end;
        __forceinline unsigned size() const {
            return first == 0 ? 0 : static_cast<unsigned>(last-first);
        }
        __forceinline T& operator[](unsigned i) {
            if(i>=size()) _invalid_parameter_noinfo();
            return first[i];
        }
    };
}
namespace std {
    class wstring {
        public:
        wstring();
        ~wstring();
        wstring& operator=(const wstring&);
        wchar_t data[8];
        int size,capacity,unk18;
    };
}
namespace ECBase {
    template<class T> class ECDynArray : public std::vector<T> {
        public:
        static T s_default;
        struct Range {
            T* begin;
            unsigned count;
        };
        __forceinline Range range() const {
            Range r = { this->first, this->size() };
            return r;
        }
        __forceinline T& operator[](unsigned i) {
            Range r=range();
            if(i<r.count) return std::vector<T>::operator[](i);
            return s_default;
        }
    };
}
namespace SmartData {
    struct NoMemberLookup;
    struct InternalStorage;
    struct ObserverNotification;
    template<class T, class L=NoMemberLookup, class S=InternalStorage, class N=ObserverNotification> class Attribute {
        public:
        T Get();
        int data[4];
    };
    template<class T, class L, class S, class N> class Attribute<ECBase::ECDynArray<T>,L,S,N> {
        public:
        ECBase::ECDynArray<T>& Get();
        int data[3];
        ECBase::ECDynArray<T> value;
    };
    template<class L, class S, class N> class Attribute<bool,L,S,N> {
        public:
        unsigned char Get();
        int data[4];
    };
}
namespace Gff4 {

    class Block;
    class BlockRef {
        public:
        Block* block;
        int unk4,offset;
        bool HasField(unsigned);
        Field* GetField(unsigned);
        void GetStructFieldRef(BlockRef*,unsigned);
        void SetUInt8(unsigned,void*);
        void SetInt32(unsigned,void*);
        void SetUInt32(unsigned,void*);
        void ResizeList(unsigned);
        void SetListElementDword(int,int*);
        void SetListElementString(int,void*);
    };
}
class CCObject {
    public:
    void SaveToStruct(Gff4::BlockRef*);
};
class CCItem : public CCObject {
    public:
    char pad0[0x1cc];
    std::wstring name;
    char pad1[0x46c-0x1e8];
    unsigned char heraldry;
    char pad2[0x4b0-0x46d];
    unsigned char droppable,stealable;
    char pad3[0x4bc-0x4b2];
    SmartData::Attribute<ECBase::ECDynArray<unsigned> > runeSlots;
    char pad4[0x4fc-0x4d8];
    SmartData::Attribute<int> materialType;
    char pad5[0x5a8-0x50c];
    SmartData::Attribute<int> cost;
    int baseCost;
    char pad6[0x5e0-0x5bc];
    SmartData::Attribute<int> damaged,stackSize;
    char pad7[0x630-0x600];
    SmartData::Attribute<bool> irremovable, indestructible, infiniteStock;
    SmartData::Attribute<unsigned> abilityId;
    SmartData::Attribute<int> recipeId;
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> > > properties,propertyPowers;
    ECBase::ECDynArray<int> propertyEffectIds,propertyVfxIds;
    int currentVfxPropertyId;
    unsigned currentVfxPower;
    void SaveToStruct(Gff4::BlockRef*);
};
class CClientExoApp {
    public:
    CCItem* GetItemById(unsigned);
};
extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x00754020
void CCItem::SaveToStruct(Gff4::BlockRef* block) {
    if (!block->block) return;
    CCObject::SaveToStruct(block);
    unsigned char byte = droppable != 0;
    block->SetUInt8(0x3f60,&byte);
    if (block->HasField(0x3f67)) {
        byte=stealable != 0;
        block->SetUInt8(0x3f67,&byte);
    }
    {
        int early=stackSize.Get();
        block->SetInt32(0x3ea,&early);
    }
    {
        unsigned early=abilityId.Get();
        block->SetUInt32(0x3f3,&early);
    }
    {
        if (block->HasField(0x3fc)) {
            int early=recipeId.Get();
            block->SetInt32(0x3fc,&early);
        }
        if (block->HasField(0x3f61)) {
            byte=(unsigned char)damaged.Get();
            block->SetUInt8(0x3f61,&byte);
        }
    }
    Gff4::Field* field=block->GetField(0x3fb);
    if (field && (field->typeWord & 0xffff)==14) {
        Gff4::BlockRef list;
        block->GetStructFieldRef(&list,0x3fb);
        if (list.block) {
            ECBase::ECDynArray<unsigned>* runes=&runeSlots.Get();
            unsigned count=runes->size();
            unsigned i;
            bool hasRune=false;
            for (i=0;i<count;i++) {
                if ((*runes)[i]!=-1u) {
                    hasRune=true;
                    break;
                }
            }
            if (!hasRune) list.ResizeList(0);
            else {
                list.ResizeList(count);
                i=0;
                do {
                    {
                        std::wstring str;
                        CCItem* item=g_clientExoApp->GetItemById((*runes)[i]);
                        if (item) str=item->name;
                        list.SetListElementString(i,&str);
                    }
                    ++i;
                }
                while (i<count);
            }
        }
    }
    int value;
    Gff4::BlockRef powerList,effectList,propertyList,vfxList;
    block->GetStructFieldRef(&propertyList,0x3f5);
    block->GetStructFieldRef(&powerList,0x3f6);
    block->GetStructFieldRef(&effectList,0x3f7);
    block->GetStructFieldRef(&vfxList,0x3fa);
    if (propertyList.block && powerList.block && effectList.block && vfxList.block) {
        ECBase::ECDynArray<SmartData::Attribute<int>>* props=&properties.Get();
        unsigned count=props->size();
        propertyList.ResizeList(count);
        powerList.ResizeList(count);
        effectList.ResizeList(count);
        vfxList.ResizeList(count);
        unsigned i=0;
        if (i<count) {
            ECBase::ECDynArray<SmartData::Attribute<int>>* powers=&propertyPowers.Get();
            do {
                value=(*props)[i].Get();
                propertyList.SetListElementDword(i,&value);
                value=(*powers)[i].Get();
                powerList.SetListElementDword(i,&value);
                effectList.SetListElementDword(i,&propertyEffectIds[i]);
                vfxList.SetListElementDword(i,&propertyVfxIds[i]);
                ++i;
            }
            while (i<count);
        }
    }
    if (block->HasField(0x3f69)) block->SetInt32(0x3f69,&currentVfxPropertyId);
    if (block->HasField(0x3f6a)) block->SetUInt32(0x3f6a,&currentVfxPower);
    if (block->HasField(0x3fd)) {
        value=baseCost;
        block->SetInt32(0x3fd,&value);
    }
    value=cost.Get();
    block->SetInt32(0x3e9,&value);
    if (block->HasField(0x3f64)) {
        byte=irremovable.Get();
        block->SetUInt8(0x3f64,&byte);
    }
    if (block->HasField(0x3f65)) {
        byte=indestructible.Get();
        block->SetUInt8(0x3f65,&byte);
    }
    if (block->HasField(0x3f66)) {
        value=materialType.Get();
        block->SetInt32(0x3f66,&value);
    }
    if (block->HasField(0x3f68)) {
        byte=infiniteStock.Get()!=0;
        block->SetUInt8(0x3f68,&byte);
    }
    if (block->HasField(0x3f6d)) {
        byte=heraldry;
        block->SetUInt8(0x3f6d,&byte);
    }
}
