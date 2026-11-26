
void __fastcall FUN_00983360(unsigned char*);
void __fastcall FUN_00926290(unsigned char**);

struct State { char* current; char* start; char* end; char* previous; void* blocksData; };
struct StateCursor { char* end; int unused; void* limit; };
void __fastcall FUN_00925520(State* s);
void FUN_00933C10(void* arg, int value, ...);
extern const char DAT_00B4AE78[];
struct GASActionBuffer_EnumerateOpVisitor {
    void* unk0;
    State* state;
    int log;
    void vfunction2(int* param_1, int, int);
};
// Pushes an enumerated value and optionally logs it.

struct StringData {
    int pad0[2];
    int unk08;
    int unk0C;
    unsigned unk10;
};
struct StringRef { StringData* data; };
void __fastcall FUN_009808A0(int* self);
struct HashEntry { int unk00; void* value; int pad08[3]; };
struct HashBlock {
    int unk00;
    unsigned mask;
    int unk08;
    __forceinline unsigned MaskHash(const StringRef* key) { return key->data->unk10 & mask; }
};
struct HashTable {
    HashBlock* table;
    int FUN_00935150(const StringRef* const& key, unsigned index);
    void* FUN_009386A0(const StringRef* key);
};
// Looks up a string key and returns the corresponding value field.

// Looks up the key's hash in this table's bucket mask; returns {table, index}, or {0, 0} when not found.
struct Key { int unk0; int unk4; int unk8; int unkC; int hash; void FUN_009808A0(); };
struct Buckets { int unk0; unsigned mask; };
struct FindResult { void* table; int index; };

struct Table {
    Buckets* buckets;
    int FUN_0099BA40(Key** volatile* keyRef, unsigned hash);
    FindResult FUN_00938700(Key** key);
};

struct Source { unsigned first; unsigned second; };
struct Record { unsigned first; unsigned second; unsigned third; unsigned fourth; };
struct FUN_00938840_Class {
    Record* records;
    int FUN_009358D0(Source**, unsigned);
    void FUN_00937190(Source**, unsigned);
    void FUN_00938840(Source**);
};

// Adds or forwards a source record.

struct UnknownOwner {
    int pad[0x9d];
    unsigned* value;
    void FUN_00936340(int);
    void FUN_00939190();
};

class GASParam {
public:
    void FUN_00980E00(int*, int);
};
class GASSuperObject {
public:
    int pad[11];
    int field_2C;
    GASParam* vfunction17(GASParam* param, void*);
};

struct Inner930 { int pad[0x290 / 4]; int unk290; };
struct Scaleform930 {
 int pad[0x78 / 4]; Inner930* volatile unk78;
 void FUN_0093ACF0(int, int, int, int);
 void FUN_0093BD20(int a, int b, int c);
};
// Forwards three arguments and the nested value to the helper.

// From src/ThirdParty_Scaleform/0x00938260_FUN_00938260.cpp
// FUNCTION: 0x00938260
void GASActionBuffer_EnumerateOpVisitor::vfunction2(int* param_1, int, int) {
    State* s = state;
    StateCursor* cursor = (StateCursor*)((char*)s + 8);
    cursor->end += 0x10;
    if ((unsigned)cursor->end >= (unsigned)cursor->limit)
        FUN_00925520((State*)cursor);
    char* entry = cursor->end;
    if (entry) {
        *entry = 5;
        int value = *param_1;
        *(int*)(entry + 4) = value;
        ++*(int*)(value + 0xc);
    }
    int logger = log;
    if (logger) {
        int value = *param_1;
        FUN_00933C10((void*)logger, (int)DAT_00B4AE78, *(int*)value);
    }
}

// From src/ThirdParty_Scaleform/0x00938630_FUN_00938630.cpp
// FUNCTION: 0x00938630
void __fastcall FUN_00938630(unsigned char** s) {
    if (s[0] - 0x30 < s[1]) {
        int n = 3;
        do {
            if (*s[0] >= 5) FUN_00983360(s[0]);
            s[0] -= 0x10;
            if (s[0] < s[1]) FUN_00926290(s);
        } while (--n);
    } else {
        if (*s[0] >= 5) FUN_00983360(s[0]);
        s[0] -= 0x10;
        if (*s[0] >= 5) FUN_00983360(s[0]);
        s[0] -= 0x10;
        if (*s[0] >= 5) FUN_00983360(s[0]);
        s[0] -= 0x10;
    }
}

// From src/ThirdParty_Scaleform/0x009386A0_FUN_009386A0.cpp
// FUNCTION: 0x009386A0
void* HashTable::FUN_009386A0(const StringRef* key) {
    const StringRef* k;
    StringData* obj = key->data;
    if ((obj->unk08 == 0) ? (k = key, true) : (k = key, false))
        FUN_009808A0((int*)obj);
    HashBlock* blk = table;
    if (blk != 0) {
        int idx = FUN_00935150(k, blk->MaskHash(key));
        if (idx >= 0) {
            HashEntry* e = (HashEntry*)((char*)table + 0xc) + idx;
            if (e != 0)
                return &e->value;
        }
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x00938700_FUN_00938700.cpp
// FUNCTION: 0x00938700
FindResult Table::FUN_00938700(Key** volatile key) {
    FindResult r;
    Key** k = key;
    Key* obj = *k;
    if (obj->unk8 == 0 ? (key = k, true) : (key = k, false)) {
        obj->FUN_009808A0();
    }
    Buckets* b = buckets;
    if (b != 0) {
        unsigned hash = (*k)->hash;
        hash &= b->mask;
        int idx = FUN_0099BA40(&key, hash);
        if (idx >= 0) {
            r.table = this;
            r.index = idx;
            return r;
        }
    }
    r.table = 0;
    r.index = 0;
    return r;
}

// From src/ThirdParty_Scaleform/0x00938840_FUN_00938840.cpp
// FUNCTION: 0x00938840
void FUN_00938840_Class::FUN_00938840(Source** source)
{
    Source* value = *source;
    unsigned key = value->first;
    Record* records = this->records;
    if (records) {
        int index = this->FUN_009358D0(source, records[0].second & key);
        if (index >= 0) {
            Record* record = (Record*)((char*)records + index * 16 + 12);
            record->first = value->first;
            Source* other = (Source*)source[1];
            record->second = other->first;
            record->third = other->second;
            return;
        }
    }
    this->FUN_00937190(source, key);
}

// From src/ThirdParty_Scaleform/0x00939190_FUN_00939190.cpp
// FUNCTION: 0x00939190
void UnknownOwner::FUN_00939190() {
    unsigned* p = value;
    if (p != 0 && *p > 0) return;
    reinterpret_cast<UnknownOwner*>(reinterpret_cast<char*>(this) + 0x274)->FUN_00936340(0);
}

// From src/ThirdParty_Scaleform/0x00939CB0_FUN_00939CB0.cpp
// FUNCTION: 0x00939CB0
GASParam* GASSuperObject::vfunction17(GASParam* param, void*)
{
    param->FUN_00980E00(&field_2C, 0);
    return param;
}

// From src/ThirdParty_Scaleform/0x0093BD20_FUN_0093BD20.cpp
// FUNCTION: 0x0093BD20
void Scaleform930::FUN_0093BD20(int a, int b, int c) {
 int last = c;
 int value = unk78->unk290;
 FUN_0093ACF0(value, a, b, last);
}
