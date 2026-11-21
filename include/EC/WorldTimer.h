#pragma once

#include <string.h>

namespace EC {
class ITimer {
public:
    ITimer();
    virtual ~ITimer();
    virtual void Update(int);
    virtual float GetDeltaSeconds();
    virtual int GetDeltaMilliseconds();
    virtual float SinceUpdate();
    virtual double GetTotalSeconds();
    unsigned __int64 unk8;
    float unk10;
    char pad14[4];
    double unk18;
};
}

namespace std {
template<class T>
struct vector {
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;
    char _Alval;
};
}

namespace Gff4 {
class FieldType {
public:
    unsigned int value;
    FieldType(unsigned int v) : value(v) {}
    FieldType(const FieldType& o) : value(o.value) {}
};
}

namespace Gff4 {
class Template {
public:
    int kind;
    int fieldCount;
    int unk8;
    int unkC;
    std::vector<void*> fields;
    Template(int k) : fields((memset(&kind, 0, 16), 0)) {
        kind = k;
    }
    ~Template() throw() {}
    void AddField(unsigned int id, FieldType typeWord);
    __forceinline void AddFieldInline(unsigned int id, unsigned int v) {
        AddField(id, FieldType(v));
    }
};
}

namespace Gff4 {
class RootedFile {
public:
    int AddTemplate(Template* t);
};
}

namespace EC {
class WorldTimer : public EC::ITimer {
public:
    WorldTimer();
    virtual ~WorldTimer();
    virtual double Update();
    virtual float SinceUpdate();
    virtual void SetFrozen(bool value);
    virtual int Load(void* reader);
    virtual void Save(void* writer);
    void Advance();
    __int64 TotalMicroseconds();
    void SetWorldTime(int day, int ms, bool update);
    void SetWorldTime(int day, int ms, int update);
    void WorldTime(int* day, unsigned int* ms);
    int AddTime(int day1, int ms1, int day2, int ms2, int* outDay, int* outMs);
    int CompareTimes(int day1, int ms1, int day2, int ms2);
    static int __stdcall DayNumber(unsigned int year, unsigned int month, unsigned int day);
    int DayNumber(int year, int month, int day);
    int MillisecondsOfDay(unsigned int hour, unsigned int minute, unsigned int second, int ms);
    int SecondsToDayMilliseconds(float seconds);
    int SecondsToDays(float seconds);
    void Freeze();
    void Unfreeze();
    void SetMinutesPerHour(unsigned char minutes);
    void SetDateTime(int year, int month, int day, int hour, int minute, int second, int ms, int flag);
    int SubtractTimes(int day1, int ms1, int day2, int ms2, int* outDay, int* outMs);
    static int DefineSaveStruct(Gff4::RootedFile* r);
    unsigned char fixedStep;  // +0x20 own, 5 files; also: uint8_t fixedStep (structs.csv, 1 files)
    char pad_0021[0x3];  // +0x21 unproven
    int fixedStepRate;  // +0x24 own, 6 files; also: unsigned char fixedStep (own, 1 files)
    unsigned __int64 worldMicroseconds;  // +0x28 own, 2 files; also: __int64 unk28 (own, 1 files), int fixedStepRate (own, 1 files), int64_t worldMicroseconds (structs.csv, 1 files)
    unsigned __int64 previousWorldMicroseconds;  // +0x30 own, 2 files; also: unsigned long long previousWorldMicroseconds (used, 1 files), int64_t previousWorldMicroseconds (structs.csv, 1 files)
    int frozenDay;  // +0x38 own, 6 files
    int frozenMilliseconds;  // +0x3C own, 6 files
    int dayOffset;  // +0x40 own, 2 files
    int millisecondOffset;  // +0x44 own, 2 files
    int minutesPerHour;  // +0x48 own, 2 files
    int millisecondsPerDay;  // +0x4C own, 6 files
    int secondsPerDay;  // +0x50 own, 2 files; also: ? secondsPerDay (own, 1 files)
    float timeScale;  // +0x54 own, 6 files
    unsigned char frozen;  // +0x58 own, 5 files; also: bool frozen (own, 4 files), uint8_t frozen (structs.csv, 1 files)
    char pad_0059[0x7];  // +0x59 to the end, unproven
};
}
