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
#include "GUI/GUIPaperdoll.h"
#include "GUI/IPaperdollLister.h"
#include <stddef.h>
#include "GUI/AppearanceSlider.h"
#include "GUI/AppearanceSliderGroup.h"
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
class TokenStringNotifier;
}
namespace GUI
{
template <class T> class AppearanceSlider;
class AppearanceSliderGroup;
} // namespace GUI
namespace Messages
{
class CharGenUpdateBeardMessage;
class ClassInfo;
} // namespace Messages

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
        int sliderId;                                   // +0x00
        LocString label;                                // +0x04
        char pad_002C[0x4];                             // +0x2C
        GUIPaperdoll::SliderEntry::Setter setter;       // +0x30
        GUIPaperdoll::SliderEntry::Getter getter;       // +0x38
        bool isInteger;                                 // +0x40
        char pad_0041[0x3];                             // +0x41
        float rangeMin;                                 // +0x44
        float rangeMax;                                 // +0x48
        char pad_004C[0x4];                             // +0x4C
    };
    DAO_DECLARE_CLASS_INFO_MEMBER(GUICharGenBase::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x00739890
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x0073A610
    virtual void RegisterClass();            // override slot 2, 0x0073B400
    virtual void RegisterMessageHandlers();  // override slot 3, 0x0073B140
    virtual ~GUICharGen();                   // override slot 4, 0x0073A680
    virtual void OnShow();                   // override slot 5, 0x007354D0
    virtual void Close();                    // override slot 6, 0x007355D0
    virtual void _purecall();                // IPaperdollLister slot 1 override (OnPaperdollChanged)
    void AddAppearanceSlider(int sliderId, int group,
                             ECBase::ECDynArray<GUIPaperdoll::SliderEntry> *sliderDefs);          // 0x00739B10
    GUICharGen(const GUICharGen &other);                                                          // 0x007399D0
    GUICharGen();                                                                                 // 0x0073B460
    bool HandleMessage(const ::CharGenResetCreatureMessage &message);                                     // 0x00738410
    bool HandleMessage(const ::CharGenSaveInfoMessage &message);                                          // 0x007371C0
    bool HandleMessage(const ::CharGenSelectAppearanceAndSoundSetMessage &message);                 // 0x00736E10
    bool HandleMessage(const ::CharGenSelectBackgroundMessage &message);                                   // 0x00736C80
    bool HandleMessage(const ::CharGenSelectClassMessage &message);                                        // 0x007369F0
    bool HandleMessage(const ::CharGenSelectGenderMessage &message);                                // 0x00736760
    bool HandleMessage(const ::CharGenSelectNameMessage &message);                                  // 0x00736F00
    bool HandleMessage(const ::CharGenSelectRaceMessage &message);                                         // 0x00736860
    bool HandleMessage(const ::CharGenSelectSpecializationMessage &message);                        // 0x00736B80
    bool HandleMessage(const ::CharGenStartAppearanceSceneMessage &message);                               // 0x00739D20
    bool HandleMessage(const ::CharGenStartMessage &message);                                              // 0x00736680
    bool HandleMessage(const ::CharGenUpdateBeardMessage &message);  // 0x00737050
    bool HandleMessage(const ::CharGenUploadInfoMessage &message);                                        // 0x00734390
    bool HandleMessage(const ::ImportHeroMessage &message);                            // 0x007386B0
    bool HandleMessage(const ::UpdateHeroAppearanceMessage &message);                                      // 0x00738550
    void RebuildPaperCreature(int arg);                                                           // 0x007356F0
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
    int beardSliderIndex;       // +0x114
    SmartData::Attribute<ECBase::ECDynArray<AppearanceSliderGroup *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr118; // +0x118
    SmartData::Attribute<ECBase::ECDynArray<AppearanceSlider<float> *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr134;                                         // +0x134
    SmartData::TokenStringNotifier *beardSliderObserver; // +0x150
};
} // namespace GUI
typedef char GUI__GUICharGen_off_attrC8[offsetof(GUI::GUICharGen, attrC8) == 0xC8 ? 1 : -1];
typedef char GUI__GUICharGen_off_attrE8[offsetof(GUI::GUICharGen, attrE8) == 0xE8 ? 1 : -1];
typedef char GUI__GUICharGen_off_paperdoll110[offsetof(GUI::GUICharGen, paperdoll110) == 0x110 ? 1 : -1];
typedef char GUI__GUICharGen_off_attr118[offsetof(GUI::GUICharGen, attr118) == 0x118 ? 1 : -1];
typedef char GUI__GUICharGen_off_attr134[offsetof(GUI::GUICharGen, attr134) == 0x134 ? 1 : -1];
typedef char GUI__GUICharGen_off_beardSliderObserver[offsetof(GUI::GUICharGen, beardSliderObserver) == 0x150 ? 1 : -1];
typedef char GUI__GUICharGen_size[sizeof(GUI::GUICharGen) == 0x154 ? 1 : -1];
typedef char GUI__GUICharGen_SliderEntry_size[sizeof(GUI::GUICharGen::SliderEntry) == 0x50 ? 1 : -1];
typedef char GUI__GUICharGen_SliderEntry_off_label[offsetof(GUI::GUICharGen::SliderEntry, label) == 0x4 ? 1 : -1];
typedef char
    GUI__GUICharGen_SliderEntry_off_rangeMin[offsetof(GUI::GUICharGen::SliderEntry, rangeMin) == 0x44 ? 1 : -1];
