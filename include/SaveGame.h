#pragma once
// SaveGame: one save file being read or written (CClientExoApp +0x14C). The one
// definition of the class. From the exe: 0x38 bytes (CClientExoApp::NewSaveGame
// 0x005D47B9 pushes 0x38 before operator new, then the constructor 0x00642BA0,
// which zeroes +0x0..+0x14 and builds the folder name string at +0x18). No
// virtual functions.
#include "ECBase/ECString.h"
#include <utility>

namespace ECBase
{
template <class T> class ECDynArray;
}
namespace Gff4
{
class RootedFile;
class Template;
class BlockRef;
} // namespace Gff4

class SaveGame
{
  public:
    struct AddInNames
    {
        ECBase::ECString first;
        ECBase::ECString second;
    };

    void RecordStorySoFarLevelUp();                                                                    // 0x00646740
    SaveGame();                                                                                        // 0x00642BA0
    ~SaveGame();                                                                                       // 0x00642E50
    bool IsFileValid();                                                                                // 0x00642BD0
    static ECBase::ECString __cdecl PlayersFolder();                                                   // 0x00642BE0
    static ECBase::ECString __cdecl SlotPrefix(int kind);                                              // 0x00642C70
    static ECBase::ECString __cdecl SlotFolder(const ECBase::ECString &character, int slot, int kind); // 0x00643DD0
    static ECBase::ECString __cdecl FindSave(const ECBase::ECString &character, int slot, int kind);   // 0x00645E00
    static ECBase::ECString __cdecl CharacterSavesFolder(const ECBase::ECString *characterFolder);     // 0x00643D00
    static ECBase::ECString __stdcall MakeNewHeroFolderName();                                         // 0x00645A60
    // Thiscall: Read 0x00645650 passes this in ecx, ret 8; the body ignores it.
    bool HasPcV40Header(const void *data, unsigned int size); // 0x006454D0
    static bool __stdcall IsSupportedVersion(void *data,
                                             unsigned int size); // 0x00645510
    bool CreateCharacterFolder();                                // 0x00645FC0
    bool CreateSlotFolder(int slot, int kind);                   // 0x006460E0
    bool LoadFromSlot(ECBase::ECString *character, int slot,
                      int kind);                                 // 0x006461B0
    bool Read(ECBase::ECString *path);                           // 0x00645650
    bool LoadAddInNames(ECBase::ECDynArray<AddInNames> *addIns); // 0x00647280
    void CreateFile();                                           // 0x006489A0
    void CreateMetaFile();                                       // 0x00648050
    void WriteMetadata(ECBase::ECString *saveName);              // 0x00648110
    void Write(int slot, int kind, ECBase::ECString *saveName,
               ECBase::ECString *copyToPath);                          // 0x00646280
    void ExportStorySoFar(int slot, int kind);                         // 0x00643F30
    void StampVersion();                                               // 0x006434F0
    bool ParseData();                                                  // 0x006488A0
    bool PrepareTemplates();                                           // 0x006486E0
    unsigned char BuildRootTemplate(Gff4::RootedFile *file);           // 0x00648530
    unsigned int BuildStorySoFarTemplate(Gff4::RootedFile *file);      // 0x00648460
    unsigned int BuildAddInTemplate(Gff4::RootedFile *file);           // 0x00647ED0
    unsigned int BuildGameStateTemplate(Gff4::RootedFile *file);       // 0x006478B0
    unsigned char BuildMetaTemplate(Gff4::RootedFile *file);           // 0x00647710
    unsigned int BuildStoryEventTemplate(Gff4::RootedFile *file);                  // 0x00647A60
    unsigned int BuildStoryLevelUpTemplate(Gff4::RootedFile *file);    // 0x00647B40
    unsigned int BuildVersionTemplate(Gff4::RootedFile *file);                     // 0x00647990
    void ForScript_LogStoryEvent(unsigned int a, const ECBase::ECString *b);          // 0x00643BF0
    static void __fastcall ForScript_SetCheatUsedFlag(SaveGame *save); // 0x00643570
    Gff4::BlockRef GetAreaStruct(const ECBase::ECString &areaName,
                                 bool create);         // 0x006439A0
    ECBase::ECString GetCampaignResource();            // 0x006453E0
    void GetCampaignStruct(Gff4::BlockRef *outHandle);           // 0x00642EF0
    void GetGameStateStruct(Gff4::BlockRef *outHandle);          // 0x00643040
    void GetMetaRootStruct(Gff4::BlockRef *outHandle);           // 0x00643120
    void GetPartyListStruct(Gff4::BlockRef *outHandle);          // 0x00642F60
    void GetPlayerCharStruct(Gff4::BlockRef *outHandle);         // 0x00642FD0
    Gff4::BlockRef GetPlayerCharCharStruct();          // 0x00643420
    Gff4::BlockRef GetRootStruct();                    // 0x00643180
    void GetStorySoFarStruct(Gff4::BlockRef *outHandle);         // 0x006431B0
    Gff4::BlockRef *GetVersionStruct(Gff4::BlockRef *outHandle); // 0x006430B0
    static void __cdecl AddAppearanceCommonFields(Gff4::Template *tmpl,
                                                  Gff4::RootedFile *writer);              // 0x00749FA0
    static unsigned int __cdecl MakeAppearanceCreatureTemplate(Gff4::RootedFile *writer); // 0x00749FF0
    static void __cdecl AddAppearancePoolFields(Gff4::Template *tmpl,
                                                Gff4::RootedFile *writer);            // 0x0074A080
    static unsigned int __cdecl MakeAppearancePoolTemplate(Gff4::RootedFile *writer); // 0x0074A0E0
    static void __cdecl AddAppearanceHeroFields(Gff4::Template *tmpl,
                                                Gff4::RootedFile *writer);            // 0x0074A170
    static unsigned int __cdecl MakeAppearanceHeroTemplate(Gff4::RootedFile *writer); // 0x0074A1A0

    unsigned __int64 timestamp;           // +0x0: zeroed 0x00642BA8; NewSaveGame / ReturnToStartMenu store
                                          // Clock::Microseconds() here
    unsigned char *fileBuffer;            // +0x8 (structs.csv)
    unsigned int fileSize;                // +0xC
    Gff4::RootedFile *saveFile;           // +0x10 (structs.csv)
    Gff4::RootedFile *metaFile;           // +0x14 (structs.csv)
    ECBase::ECString characterFolderName; // +0x18: wstring constructor 0x00642BB9
    int unk34;                            // +0x34
    static int s_areaTemplate;           // 0x00C34BD0
};
