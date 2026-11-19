namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

class ArrivalPoint {
public:
    int areaResRef[0x44 / 4];
    std::wstring areaTag;
    std::wstring waypointTag;
    int flags7C;
    int pad80[4];
    int pad90[4];
    ArrivalPoint();
    ~ArrivalPoint();
    void* operator=(void* src);
};

class GameModeData {
public:
    virtual void FreeContents();
    virtual ~GameModeData() {}
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    int baseData[2];
};

class GameModeLoadingData : public GameModeData {
public:
    std::wstring moduleName;      // +0xC
    int pad28[2];                 // +0x28
    ArrivalPoint arrivalPoint;    // +0x30
    int saveSlot;                 // +0xD0
    int saveKind;                 // +0xD4
    std::wstring copyToPath;      // +0xD8
    std::wstring saveName;        // +0xF4
    GameModeLoadingData(int kind, void* request);
    ~GameModeLoadingData();
    void InitDefaults();
};

// FUNCTION: 0x006C5640
GameModeLoadingData::GameModeLoadingData(int kind, void* request)
{
    InitDefaults();
    baseData[0] = kind;
    arrivalPoint = request;
}
