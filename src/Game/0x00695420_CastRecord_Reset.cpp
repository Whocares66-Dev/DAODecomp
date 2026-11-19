namespace std {
class wstring {
public:
    wstring& operator=(const wchar_t* s);
    int unkData[7];
};
}

extern const wchar_t g_emptyString[];

class CastRecord {
public:
    void Reset();
    int unk0;
    int unk4;
    unsigned int unk8;
    int impactCounter;
    float locX;
    float locY;
    float locZ;
    float locW;
    std::wstring eventName;
    unsigned int itemId;
    int targetHook;
};

// FUNCTION: 0x00695420
void CastRecord::Reset()
{
    *(volatile int*)&unk0 = 0;
    *(volatile int*)&unk4 = -1;
    *(volatile unsigned int*)&unk8 = 0x80000000;
    *(volatile int*)&impactCounter = 1;
    *(volatile float*)&locX = 0.0f;
    *(volatile float*)&locY = 0.0f;
    *(volatile float*)&locZ = 0.0f;
    eventName = g_emptyString;
    itemId = 0xffffffff;
    targetHook = 0;
}
