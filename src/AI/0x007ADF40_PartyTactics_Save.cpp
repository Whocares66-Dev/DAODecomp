extern "C" void __cdecl _invalid_parameter_noinfo();
// best attempt, score 254 (0 = match), openai:gpt-6.1-terra: Score 254 at best, 21 checks; differs from +0x3: this/preset array/count occupy ebx/ebp/edi instead of ebp/edi/ebx, first loop uses different index address and byte-store ordering, later loop bounds/address scheduling also differ. Tried typed ECDynArray size/operator[], explicit and volatile offsets, separate counts, loop shapes, first-pointer capture. Volatile offset placed stack induction variable correctly, but perturbs allocation.
namespace Gff4 {
class BlockRef {
public:
    void* a; int b, c;
    BlockRef GetStructField(unsigned int id);
    BlockRef* GetStructListField(BlockRef* out, unsigned int id);
    void* GetStructFieldRef(void* out, unsigned int id);
    void* GetStructListElement(void* out, unsigned int index);
    void ResizeList(unsigned int count);
    void SetUInt8(unsigned int id, void* value);
    void SetListUInt8(unsigned int index, unsigned char* value);
    bool HasField(unsigned int id);
};
}
class Stub { public: unsigned char GetByte_0xC(); void* GetAddress_0xC(); };
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0; T* first; T* last; int cap;
    static T s_default;
    __forceinline unsigned size() const { if (!first) return 0; return last-first; }
    __forceinline T& at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return at(i);
        return s_default;
    }
};
}
class PartyTacticEntry;
namespace SmartData {
class NoMemberLookup {}; class IndexedPointerMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L=NoMemberLookup, class S=InternalStorage, class N=ObserverNotification> class Attribute {
public:
    int pad[4];
    T Get();
};
}
namespace SmartData {
template<class T, class L, class S, class N> class Attribute<ECBase::ECDynArray<T>, L, S, N> {
public:
    int pad[7];
    ECBase::ECDynArray<T>& Get();
};
}
class PartyTactics {
public:
    int pad0[0x58/4]; int ownerId;
    SmartData::Attribute<bool> enabled;
    SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*> > tacticsList;
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> > > presetIdList;
    ECBase::ECDynArray<ECBase::ECDynArray<PartyTacticEntry*> > customPresets;
    SmartData::Attribute<int> numCustomSlots, presetIndex, presetType;
    SmartData::Attribute<bool> dirty;
    void WriteEntriesToSave(Gff4::BlockRef*, ECBase::ECDynArray<PartyTacticEntry*>*);
    void Save(Gff4::BlockRef* gffStruct);
};
// FUNCTION: 0x007ADF40
void PartyTactics::Save(Gff4::BlockRef* gffStruct)
{
    if (gffStruct->a) {
        Gff4::BlockRef local_30 = gffStruct->GetStructField(0x41b6);
        if (local_30.a) {
            *(unsigned char*)&gffStruct = enabled.Get();
            local_30.SetUInt8(0x41b7, &gffStruct);
            if (local_30.HasField(0x41c0)) {
                *(unsigned char*)&gffStruct = dirty.Get();
                local_30.SetUInt8(0x41c0, &gffStruct);
                *(unsigned char*)&gffStruct = presetType.Get();
                local_30.SetUInt8(0x41c1, &gffStruct);
                *(unsigned char*)&gffStruct = presetIndex.Get();
                local_30.SetUInt8(0x41c2, &gffStruct);
                unsigned count, j;
                Gff4::BlockRef local_24;
                local_30.GetStructFieldRef(&local_24, 0x41c3);
                if (local_24.a) {
                    ECBase::ECDynArray<SmartData::Attribute<int> >* pv = &presetIdList.Get();
                    if (!pv->first) count = 0; else count = pv->size();
                    local_24.ResizeList(count);
                    j = 0;
                    if (j < count) {
                    do {
                        *(volatile unsigned char*)&gffStruct = (unsigned char)(*pv)[j].Get();
                        local_24.SetListUInt8(j, (unsigned char*)&gffStruct);
                        ++j;
                    } while (j < count);
                    }
                }
                Gff4::BlockRef local_18;
                local_30.GetStructListField(&local_18, 0x41c4);
                if (local_18.a) {
                    count = customPresets.size();
                    local_18.ResizeList(count);
                    for (j = 0; j < count; j++) {
                        Gff4::BlockRef local_c;
                        local_18.GetStructListElement(&local_c, j);
                        if (local_c.a) WriteEntriesToSave(&local_c, &customPresets[j]);
                    }
                }
            }
            WriteEntriesToSave(&local_30, &tacticsList.Get());
        }
    }
}

