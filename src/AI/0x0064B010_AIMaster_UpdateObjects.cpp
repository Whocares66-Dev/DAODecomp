namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
    char raw[0x1c];
};
}

class CCArea {
public:
    void RebuildCreatureTree();
};

class CCModule {
public:
    void UpdateAreaList();
};

class CClientExoApp {
public:
    char pad0[0x100];
    unsigned char worldClocksStopped;
    int GetGameMode();
    void* GetControlledCreatureArea();
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;
extern int DAT_00b06afc[5];

class Clock {
public:
    static unsigned __int64 Microseconds();
};

class LevelList {
public:
    void* NextObject();
    char pad0[0x14];
};

typedef void (__thiscall *VF)(void*);

class AIMaster {
public:
    void UpdateObjects();
    void Update(unsigned char param_1);
    LevelList levelLists[5];
    char pad64[0x10];
    int recordScriptNames;
    ECBase::ECString scriptNames;
    int unk94;
    int unk98;
    int unk9c;
};

// FUNCTION: 0x0064B010
void AIMaster::UpdateObjects()
{
    if (g_clientExoApp->worldClocksStopped != 0) {
        return;
    }
    bool unlimited = g_clientExoApp->GetGameMode() == 9;
    Update(!unlimited);
    void* area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0) {
        ((CCArea*)area)->RebuildCreatureTree();
    }
    int first;
    int carry = 0;
    int* bud = &DAT_00b06afc[4];
    LevelList* list = &levelLists[4];
    int done;
    void* firstObj;
    do {
        unsigned __int64 start = Clock::Microseconds();
        __int64 budget = (__int64)(*bud - carry);
        if (budget <= 0) {
            budget = 0;
        }
        first = 1;
        done = 0;
        firstObj = 0;
        unsigned __int64 now;
        do {
            now = Clock::Microseconds();
            if (first == 1 || unlimited || (__int64)(now - start) <= budget) {
                void* obj = list->NextObject();
                if (first == 1) {
                    firstObj = obj;
                }
                scriptNames.Assign(L"");
                recordScriptNames = 0;
                unk94 = 0;
                unk98 = 0;
                unk9c = -1;
                if (obj == 0 || (obj == firstObj && first != 1)) {
                    done = 1;
                } else if (*((char*)obj + 0x2c5) != 0) {
                    ((VF)(*(void***)obj)[0x15c / 4])(obj);
                    ((VF)(*(void***)obj)[0x64 / 4])(obj);
                }
                first = 0;
                if (done) {
                    break;
                }
            }
        } while (unlimited || (__int64)(now - start) <= budget);
        int elapsed = (int)Clock::Microseconds() - (int)start;
        int used = elapsed - *bud;
        carry += (used < 0) ? 0 : used;
        list = list - 1;
        bud = bud - 1;
    } while ((int)bud >= (int)&DAT_00b06afc[0]);
    if (g_clientExoApp->GetModule() != 0) {
        g_clientExoApp->GetModule()->UpdateAreaList();
    }
}
