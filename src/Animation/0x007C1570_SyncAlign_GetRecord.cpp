class CCCreature;

struct SyncRecord {
    SyncRecord() {
        f0 = 0;
        rate = 0.0f;
        f4 = 0;
        f8 = 0;
        flag10 = 0;
        value14 = 1.0f;
        flag11 = 0;
    }
    int f0;
    int f4;
    int f8;
    float rate;
    unsigned char flag10;
    unsigned char flag11;
    unsigned char pad12[2];
    float value14;
};

void* operator_new(unsigned int size);

class SyncAlign {
public:
    SyncRecord* GetRecord();

    int partnerId;
    int followerId;
    CCCreature* owner;
    SyncRecord* record;
};

// FUNCTION: 0x007C1570
SyncRecord* SyncAlign::GetRecord()
{
    if (record == 0) {
        record = new SyncRecord;
    }
    return record;
}
