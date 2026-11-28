#pragma once
#include "NoWinClassMacros.h"
// GUI::GUICharGen (sizeof 0x154: Clone 0x0073A610 allocates 0x154, then the
// copy constructor). Bases: GUICharGenBase (0xC4) and IPaperdollLister at +0xC4
// (the table at +196).
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GUI/GUICharGenBase.h"
#include "GUI/IPaperdollLister.h"
#include <stddef.h>
class ImportHeroMessage;
class CharGenResetCreatureMessage;
class CharGenSaveInfoMessage;
class CharGenSelectAppearanceAndSoundSetMessage;
class CharGenSelectBackgroundMessage;
class CharGenSelectClassMessage;
class CharGenSelectGenderMessage;
class CharGenSelectNameMessage;
class CharGenSelectRaceMessage;
class CharGenSelectSpecializationMessage;
class CharGenStartAppearanceSceneMessage;
class CharGenStartMessage;
class CharGenUpdateBeardMessage;
class CharGenUploadInfoMessage;
class UpdateHeroAppearanceMessage;
namespace SmartData
{
class TokenStringObserver;
}
namespace GUI
{
template <class T> class AppearanceSlider;
class AppearanceSliderGroup;
class GUIPaperdoll;
} // namespace GUI
namespace Messages
{
class CharGenUpdateBeardMessage;
class ClassInfo;
} // namespace Messages

namespace SmartData
{
class TokenStringObserver;
}
namespace GUI
{
class GUICharGen : public GUI::GUICharGenBase, public GUI::IPaperdollLister
{
  public:
    // Element of the slider definition vector AddAppearanceSlider reads (80
    // bytes; the exe copies it at 0x00734560, assigns it at 0x007345D0). +0x2C is
    // not copied by either and +0x4C is the tail; both stay unproven.
    class SliderEntry
    {
      public:
        SliderEntry(const SliderEntry &src);            // 0x00734560
        SliderEntry &operator=(const SliderEntry &src); // 0x007345D0
        int unk0;                                       // +0x0
        unsigned char unk4;                             // +0x4
        int unk8;                                       // +0x8
        ECBase::ECString name;                          // +0xC
        unsigned char unk28;                            // +0x28
        unsigned char unk29;                            // +0x29
        unsigned char unk2A;                            // +0x2A
        char pad_002B[0x5];                             // +0x2B, +0x2C is not copied
        int unk30;                                      // +0x30
        int unk34;                                      // +0x34
        int unk38;                                      // +0x38
        int unk3C;                                      // +0x3C
        bool unk40;                                     // +0x40
        char pad_0041[0x3];                             // +0x41
        float unk44;                                    // +0x44
        float unk48;                                    // +0x48
        char pad_004C[0x4];                             // +0x4C
    };
    DAO_DECLARE_CLASS_INFO_MEMBER(GUICharGenBase::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00739890
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0073A610
    virtual int RegisterClass();                 // override slot 2, 0x0073B400
    virtual void RegisterMessageHandlers();      // override slot 3, 0x0073B140
    virtual ~GUICharGen();                       // override slot 4, 0x0073A680
    virtual void OnShow();                       // override slot 5, 0x007354D0
    virtual void Close();                        // override slot 6, 0x007355D0
    virtual void _purecall();                    // IPaperdollLister slot 1 override (OnPaperdollChanged)
    void AddAppearanceSlider(int sliderId, int group,
                             void *sliderDefs);                                                   // 0x00739B10
    GUICharGen(const GUICharGen &other);                                                          // 0x007399D0
    GUICharGen();                                                                                 // 0x0073B460
    bool HandleMessage_CharGenResetCreatureMessage(void *msg);                                    // 0x00738410
    bool HandleMessage_CharGenSaveInfoMessage(void *msg);                                         // 0x007371C0
    bool HandleMessage_CharGenSelectAppearanceAndSoundSetMessage(int *msg);                       // 0x00736E10
    bool HandleMessage_CharGenSelectBackgroundMessage(int *msg);                                  // 0x00736C80
    bool HandleMessage_CharGenSelectClassMessage(int *msg);                                       // 0x007369F0
    bool HandleMessage_CharGenSelectGenderMessage(int *msg);                                      // 0x00736760
    bool HandleMessage_CharGenSelectNameMessage(int *msg);                                        // 0x00736F00
    bool HandleMessage_CharGenSelectRaceMessage(int *msg);                                        // 0x00736860
    bool HandleMessage_CharGenSelectSpecializationMessage(int *msg);                              // 0x00736B80
    bool HandleMessage_CharGenStartAppearanceSceneMessage(int *msg);                              // 0x00739D20
    bool HandleMessage_CharGenStartMessage(int *msg);                                             // 0x00736680
    bool HandleMessage_CharGenUpdateBeardMessage(const Messages::CharGenUpdateBeardMessage &msg); // 0x00737050
    bool HandleMessage_CharGenUploadInfoMessage(void *msg);                                       // 0x00734390
    bool HandleMessage_ImportHeroMessage(const ImportHeroMessage &msg);                           // 0x007386B0
    bool HandleMessage_UpdateHeroAppearanceMessage(int *msg);                                     // 0x00738550
    void RebuildPaperCreature(int arg);                                                           // 0x007356F0
    void RegisterHandler_CharGenResetCreatureMessage();                                           // 0x007388C0
    void RegisterHandler_CharGenSaveInfoMessage();                                                // 0x00737FF0
    void RegisterHandler_CharGenSelectAppearanceAndSoundSetMessage();                             // 0x00737D30
    void RegisterHandler_CharGenSelectBackgroundMessage();                                        // 0x00737C80
    void RegisterHandler_CharGenSelectClassMessage();                                             // 0x00737B20
    void RegisterHandler_CharGenSelectGenderMessage();                                            // 0x007379C0
    void RegisterHandler_CharGenSelectNameMessage();                                              // 0x00737DE0
    void RegisterHandler_CharGenSelectRaceMessage();                                              // 0x00737A70
    void RegisterHandler_CharGenSelectSpecializationMessage();                                    // 0x00737BD0
    void RegisterHandler_CharGenStartAppearanceSceneMessage();                                    // 0x0073A560
    void RegisterHandler_CharGenStartMessage();                                                   // 0x00737910
    void RegisterHandler_CharGenUpdateBeardMessage();                                             // 0x00737E90
    void RegisterHandler_CharGenUploadInfoMessage();                                              // 0x00737F40
    void RegisterHandler_ImportHeroMessage();                                                     // 0x00738A20
    void RegisterHandler_UpdateHeroAppearanceMessage();                                           // 0x00738970
    void UpdatePaperdoll(float dt);                                                               // 0x007343C0

    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attrC8; // +0xC8
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attrD8; // +0xD8
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attrE8;                 // +0xE8
    GUIPaperdoll *paperdoll110; // +0x110
    int unk114;                 // +0x114
    SmartData::Attribute<ECBase::ECDynArray<AppearanceSliderGroup *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr118; // +0x118
    SmartData::Attribute<ECBase::ECDynArray<AppearanceSlider<float> *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr134;                            // +0x134
    SmartData::TokenStringObserver *unk150; // +0x150

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h).
  public:
    bool HandleMessage(const ::CharGenResetCreatureMessage &message);
    bool HandleMessage(const ::CharGenSaveInfoMessage &message);
    bool HandleMessage(const ::CharGenSelectAppearanceAndSoundSetMessage &message);
    bool HandleMessage(const ::CharGenSelectBackgroundMessage &message);
    bool HandleMessage(const ::CharGenSelectClassMessage &message);
    bool HandleMessage(const ::CharGenSelectGenderMessage &message);
    bool HandleMessage(const ::CharGenSelectNameMessage &message);
    bool HandleMessage(const ::CharGenSelectRaceMessage &message);
    bool HandleMessage(const ::CharGenSelectSpecializationMessage &message);
    bool HandleMessage(const ::CharGenStartAppearanceSceneMessage &message);
    bool HandleMessage(const ::CharGenStartMessage &message);
    bool HandleMessage(const ::CharGenUpdateBeardMessage &message);
    bool HandleMessage(const ::CharGenUploadInfoMessage &message);
    bool HandleMessage(const ::ImportHeroMessage &message);
    bool HandleMessage(const ::UpdateHeroAppearanceMessage &message);
};
} // namespace GUI
typedef char GUI__GUICharGen_off_attrC8[offsetof(GUI::GUICharGen, attrC8) == 0xC8 ? 1 : -1];
typedef char GUI__GUICharGen_off_attrE8[offsetof(GUI::GUICharGen, attrE8) == 0xE8 ? 1 : -1];
typedef char GUI__GUICharGen_off_paperdoll110[offsetof(GUI::GUICharGen, paperdoll110) == 0x110 ? 1 : -1];
typedef char GUI__GUICharGen_off_attr118[offsetof(GUI::GUICharGen, attr118) == 0x118 ? 1 : -1];
typedef char GUI__GUICharGen_off_attr134[offsetof(GUI::GUICharGen, attr134) == 0x134 ? 1 : -1];
typedef char GUI__GUICharGen_off_unk150[offsetof(GUI::GUICharGen, unk150) == 0x150 ? 1 : -1];
typedef char GUI__GUICharGen_size[sizeof(GUI::GUICharGen) == 0x154 ? 1 : -1];
typedef char GUI__GUICharGen_SliderEntry_size[sizeof(GUI::GUICharGen::SliderEntry) == 0x50 ? 1 : -1];
typedef char GUI__GUICharGen_SliderEntry_off_name[offsetof(GUI::GUICharGen::SliderEntry, name) == 0xC ? 1 : -1];
typedef char GUI__GUICharGen_SliderEntry_off_unk44[offsetof(GUI::GUICharGen::SliderEntry, unk44) == 0x44 ? 1 : -1];
