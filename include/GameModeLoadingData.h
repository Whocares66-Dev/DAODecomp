#pragma once
namespace ECBase {
class ECString {
public:
    int pad[7];
    void Assign(const wchar_t* s);
};
}
namespace std {
struct wstring : ECBase::ECString {
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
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
    union {
        int baseData[2];
        struct { int kind4; unsigned char flag8; char pad9[3]; };
    };
};
class GameModeLoadingData : public GameModeData {
public:
    virtual ~GameModeLoadingData();
    virtual void vf14();
    void InitDefaults();
    GameModeLoadingData(int kind, unsigned char flag, void* name);
    GameModeLoadingData(int kind, void* request);
    GameModeLoadingData(int kind, int a, int b, void* name, void* desc);
    std::wstring moduleName;
    int pad28[2];
    ArrivalPoint arrivalPoint;
    int saveSlot;
    int saveKind;
    std::wstring copyToPath;
    std::wstring saveName;
};


