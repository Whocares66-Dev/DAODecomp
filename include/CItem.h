#pragma once

// Units on the real header chain (SmartData/Attribute.h, e.g. through CCObject.h) use the real <string>; the legacy declaration
// is kept for the matched files written against it, which must not change.
#ifndef DAO_SMARTDATA_ATTRIBUTE_REAL
namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
wstring(const wstring& other);
};
}
#endif

class ItemLocation {
public:
    int index;
    int group;
    int slot;
    int set;
    int field4;
    int field5;
    static ItemLocation s_invalidLocation;
};

class CItem {
public:
    virtual ~CItem();  // slot 0, 0x00A66550
    virtual void SetBaseItem(unsigned short baseItemId);  // new slot 1, matched, 0x00A66770
    CItem();
    CItem(const CItem& other);
    unsigned int GetEquippableSlots();
    bool IsTwoHanded();
    bool IsHeavyOneHanded();
    int* GetInventorySize(int* out);
    void SetVariation(unsigned char variation);
    unsigned char flag4;  // +0x4 own, 2 files; also: int unk4 (used, 1 files)
    char pad_0005[0x3];  // +0x5 unproven
    unsigned int ownerId;  // +0x8 own, 2 files
    ItemLocation location;  // +0xC own, 2 files [width from tsv]
    unsigned short baseItemRow;  // +0x24 own, 8 files
    unsigned char variation;  // +0x26 own, 5 files
    char pad_0027[0x1];  // +0x27 unproven
    unsigned int tintOverride;  // +0x28 own, 3 files
    unsigned char heraldry;  // +0x2C own, 3 files
    char pad_002D[0x3];  // +0x2D unproven
    std::wstring modelName;  // +0x30 own, 4 files; also: wstring_s modelName (own, 1 files)
    std::wstring iconName;  // +0x4C own, 4 files; also: wstring_s iconName (own, 1 files)
};
