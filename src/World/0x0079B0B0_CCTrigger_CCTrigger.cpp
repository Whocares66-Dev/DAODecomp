// 0x0079B0B0 CCTrigger::CCTrigger.
#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"

// the exe calls these out of line
namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::~basic_string();
}
extern unsigned char DAT_00B593FE;

class CCTrigger : public CCObject {
public:
    virtual int RestoreState();                   // folded stub 0x005BDCF0
    virtual int Update();                         // 0x00798DB0
    virtual int ContainsPoint(void* point);
    virtual void RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void*otherObject, unsigned char runNow);
    virtual void LoadFromStruct(void*gff4Struct);
    virtual void RemoveFromArea();
    virtual void SetLocation(CCArea *area, void*position, int flag);
    CCTrigger();
    virtual ~CCTrigger();
    virtual void SaveToStruct(void*);
    virtual int ReadFields(void*, void*, void*);
    std::wstring linkedTo;
    unsigned char linkedToFlags;
    unsigned char pad45D[3];
    std::wstring keyName;
    int autoRemoveKey;
    int trapOneShot;
    unsigned char cursor;
    unsigned char padc[3];
    float highlightHeight;
    int pointCount;
    Math::Vector4f* points;
    int outlineCount;
    unsigned int* outlineIndices;
    int pad49C;
    int creatorId;
    int unk4A4;
    int unk4A8;
    unsigned short unk4AC;
    unsigned short pad4AE;
    std::vector<unsigned int> unk4B0;
    float minX, maxX, minY, maxY;
    int unk4D0;
    int pad4D4[3];
    float unk4E0, unk4E4, unk4E8;
    int unk4EC;
    float unk4F0, unk4F4, unk4F8;
    int unk4FC;
    int spawnHandled;
};

#pragma inline_depth(0)
// FUNCTION: 0x0079B0B0
CCTrigger::CCTrigger() : CCObject(DAT_00B593FE, -1), linkedToFlags(0), autoRemoveKey(0), trapOneShot(1), cursor(0),
    highlightHeight(0.1f), pointCount(0), points(0), outlineCount(0), outlineIndices(0), pad49C(0), creatorId(-1),
    unk4A4(-1), unk4A8(-1), unk4AC(0), unk4B0(0), minX(0.0f), maxX(0.0f), minY(0.0f), maxY(0.0f), unk4D0(0)
{
    unk4E0 = 0.0f;
    unk4E4 = 0.0f;
    unk4E8 = 0.0f;
    unk4F0 = 0.0f;
    unk4F4 = 0.0f;
    unk4F8 = 0.0f;
    *(volatile int*)&spawnHandled = 0;
    g_clientExoApp->aiMaster->SetAILevel(this, 0);
}
