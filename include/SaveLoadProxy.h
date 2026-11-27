#pragma once
#include "NoWinClassMacros.h"
// SaveLoadProxy: the save/load coordinator (g_clientExoApp->saveLoadProxy, +0x150). The one definition of the class.
// From the exe: SmartData::SmartObject at +0 (slots 0-4 overridden: GetClassInfo 0x006D0420, Clone 0x006D06B0,
// RegisterClass 0x006D2210, RegisterMessageHandlers 0x006D2180, destructor 0x006D15B0); 0x184 bytes
// (CClientExoApp::Initialize 0x005DBF08 pushes 0x184 before operator new, then the constructor 0x006D2230).
// Every member below is built or stored by the constructor; the names the constructor registers with the smart-data tree
// are in the comments (OpenSlot, SavingEnabled, Mode, CurrentHero, CurrentHeroDir, SaveFileList, HeroList,
// ImportItemIssues, SaveName).
#include "SmartData/SmartObject.h"
#include "Messages/ClassInfo.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

class SaveFileInfo;
class HeroInfo;
class DeleteHeroMessage;
class DeleteSaveGameMessage;
class LoadGameMessage;
class SaveGameMessage;
class SelectHeroMessage;
class SaveLoadModeMessage;

class LoadExternalSaveMessage;
class RefreshHeroesForImportMessage;
class RefreshHeroesMessage;
class ResumeGameMessage;
class SaveKeyFrameMessage;
class SetSaveLoadModeMessage;
class SaveLoadProxy : public SmartData::SmartObject {
public:
    // One row of a std::vector (stride 0x50: _Copy_opt 0x006CB5D0 `add esi, 0x50`, allocate 0x006CB570 n*5*16): two
    // ECStrings and four scalars. No virtual functions. Copy/assignment copies +0x1C, +0x20, +0x28, +0x2C and never
    // reads +0x24 or +0x4C..+0x50, so nothing is known of them beyond the size.
    class SaveEntry {
    public:
        SaveEntry();                         // 0x006CB380, plain ret
        ~SaveEntry();                        // 0x006CB3D0, plain ret
        SaveEntry(const SaveEntry& other);   // 0x006CB4F0, ret 4

        ECBase::ECString first;              // +0x00
        unsigned int unk1C;                  // +0x1C
        unsigned int unk20;                  // +0x20
        char pad24[4];                       // +0x24: not copied
        unsigned int unk28;                  // +0x28
        unsigned int unk2C;                  // +0x2C
        ECBase::ECString second;             // +0x30
        char pad4C[4];                       // +0x4C: not copied
    };
    SaveLoadProxy();                           // 0x006D2230
    SaveLoadProxy(const SaveLoadProxy& other); // 0x006D0530
    virtual Messages::ClassInfo* GetClassInfo();
    virtual SmartData::SmartObject* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SaveLoadProxy();                  // 0x006D02C0

    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE()       // StaticClassInfo 0x006CB690
    static bool CanSaveOrLoad();               // 0x006CB740
    bool CanOpenForRead(void* path);           // 0x006CB910
    unsigned char KeyFrameTimer(float dt);     // 0x006CB330
    void PublishSavingEnabled();               // 0x006CB6F0
    void SetFlag_0x170(bool value);            // 0x006CBA90
    void SetMode(int value);                   // 0x006D1A50
    void ResetForPregame();                    // 0x006D0720
    void ChooseHero();                         // 0x006CBF10
    void ChooseHeroAndRefreshSaves();          // 0x006D15D0
    void ClearHeroList();                      // 0x006CE9D0
    void ClearSaves();                         // 0x006CF4E0
    void RefreshSaves();                       // 0x006D1160
    bool ImportHeroFromSave(unsigned int heroIndex, unsigned int saveIndex, bool appearanceOnly, bool refreshSaves);  // 0x006D1850
    static void __stdcall ReadMetaAreaName(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest);  // 0x006CC130
    static void __stdcall ReadMetaClass(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* destLocString, unsigned int* volatile outClassId);  // 0x006CC300
    static void __stdcall ReadMetaSaveName(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest);  // 0x006CC1D0
    static void __stdcall ReadMetaStoryText(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest);  // 0x006CC270
    static void __stdcall ReadMetaTimePlayed(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest);  // 0x006CC040
    bool FindResumePath(ECBase::ECString* outPath);  // 0x006CC8C0
    static ECBase::ECString __stdcall ScreenshotPath(const ECBase::ECString& character, int slot, int kind, bool checkExists);  // 0x006CB7A0

    bool HandleMessage_DeleteHeroMessage(const ::DeleteHeroMessage& message);  // 0x006D0900
    bool HandleMessage_DeleteSaveGameMessage(const ::DeleteSaveGameMessage& message);  // 0x006D16B0
    bool HandleMessage_LoadExternalSaveMessage(const ::LoadExternalSaveMessage& message);  // 0x006CBAC0
    bool HandleMessage_LoadGameMessage(const ::LoadGameMessage& message);  // 0x006D1E60
    bool HandleMessage_RefreshHeroesForImportMessage(const ::RefreshHeroesForImportMessage& message);  // 0x006D08A0
    static bool __stdcall HandleMessage_RefreshHeroesMessage(int);  // 0x006D0890
    bool HandleMessage_ResumeGameMessage(const ::ResumeGameMessage& message);  // 0x006D15E0
    bool HandleMessage_SaveGameMessage(const ::SaveGameMessage& message);  // 0x006D1C60
    bool HandleMessage_SaveKeyFrameMessage(const ::SaveKeyFrameMessage& message);  // 0x006CB370
    bool HandleMessage_SelectHeroMessage(const ::SelectHeroMessage& message);  // 0x006D1790
    bool HandleMessage_SetSaveLoadModeMessage(const ::SetSaveLoadModeMessage& message);  // 0x006D1C40
    void RegisterHandler_DeleteHeroMessage();              // 0x006D1530
    void RegisterHandler_DeleteSaveGameMessage();          // 0x006D1B40
    void RegisterHandler_LoadExternalSaveMessage();        // 0x006CBD70
    void RegisterHandler_LoadGameMessage();                // 0x006D2100
    void RegisterHandler_RefreshHeroesForImportMessage();  // 0x006D14B0
    void RegisterHandler_RefreshHeroesMessage();           // 0x006D1430
    void RegisterHandler_ResumeGameMessage();              // 0x006D1AC0
    void RegisterHandler_SaveGameMessage();                // 0x006D2080
    void RegisterHandler_SaveKeyFrameMessage();            // 0x006CBDF0
    void RegisterHandler_SelectHeroMessage();              // 0x006D1BC0
    void RegisterHandler_SetSaveLoadModeMessage();         // 0x006D2000

    unsigned char savingAllowed;                // +0x58: 0x00694BB0 in GameMode::Enter
    SmartData::Attribute<bool> savingEnabled;   // +0x5C: "SavingEnabled" (0x006D2291)
    SmartData::Attribute<int> nextManualSlot;   // +0x6C: registered "OpenSlot" (0x006D22A8)
    SmartData::Attribute<int> nextAutoSlot;     // +0x7C: 0x006D22BD
    SmartData::Attribute<int> nextQuickSlot;    // +0x8C: 0x006D22D5
    SmartData::Attribute<int> nextPostCampaignSlot;  // +0x9C: 0x006D22ED
    SmartData::Attribute<int> mode;             // +0xAC: "Mode" (0x006D2301)
    SmartData::Attribute<ECBase::ECString> currentHero;     // +0xBC: "CurrentHero" (0x006D2320)
    SmartData::Attribute<ECBase::ECString> currentHeroDir;  // +0xE4: "CurrentHeroDir" (0x006D2348)
    SmartData::Attribute<ECBase::ECString> saveName;        // +0x10C: "SaveName" (0x006D2366)
    SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>, SmartData::IndexedPointerMemberLookup> saveFileList;  // +0x134: "SaveFileList" (0x006D2386)
    SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>, SmartData::IndexedPointerMemberLookup> heroList;          // +0x150: "HeroList" (0x006D23AF)
    float keyFrameSeconds;                      // +0x16C: 0x006D23C3
    SmartData::Attribute<bool> importItemIssues;  // +0x170: "ImportItemIssues" (0x006D23D4)
    unsigned char field180;                     // +0x180: 0x006D23E9
    unsigned char field181;                     // +0x181: 0x006D23EF

    // Overloads the handler templates are named by (Messages/Private/MemberFunctionMessageHandler.h); the
    // registrations in the sources use the library-named HandleMessage_<Message> members.
public:
    bool HandleMessage(const ::DeleteHeroMessage& message);
    bool HandleMessage(const ::DeleteSaveGameMessage& message);
    bool HandleMessage(const ::LoadExternalSaveMessage& message);
    bool HandleMessage(const ::LoadGameMessage& message);
    bool HandleMessage(const ::RefreshHeroesForImportMessage& message);
    bool HandleMessage(const ::RefreshHeroesMessage& message);
    bool HandleMessage(const ::ResumeGameMessage& message);
    bool HandleMessage(const ::SaveGameMessage& message);
    bool HandleMessage(const ::SaveKeyFrameMessage& message);
    bool HandleMessage(const ::SelectHeroMessage& message);
    bool HandleMessage(const ::SetSaveLoadModeMessage& message);
};
typedef char SaveLoadProxy_SaveEntry_size[sizeof(SaveLoadProxy::SaveEntry) == 0x50 ? 1 : -1];
