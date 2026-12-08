#pragma once
// DebugOptions: the debug-option block of CClientOptions (+0x57C, 0x2F8 bytes:
// the next member starts at +0x874). A SmartObject (vftable slot 4 is the
// destructor 0x005E5EF0, deleting; constructor 0x006F8A80, destructor
// 0x006F9CE0).
#include <stddef.h>
#include <map>
#include "ECBase/ECString.h"
#include "SmartData/SmartObject.h"

class DebugOptions : public SmartData::SmartObject
{
  public:
    struct Range
    {
        float a;
        float b;
        Range() : a(0), b(0)
        {
        }
        Range(float minVal, float maxVal) : a(minVal), b(maxVal)
        {
        }
    };

    class SliderRangeMap
    {
      public:
        SliderRangeMap(Range defaultRange);                            // 0x006F89F0
        SliderRangeMap(const SliderRangeMap &other);                   // 0x005E5B30
        ~SliderRangeMap();                                             // 0x005E5AA0
        bool Insert(const ECBase::ECString &name, const Range &range); // 0x006F8960

        std::map<ECBase::ECString, Range> ranges; // +0x00
        ECBase::ECString name;                    // +0x0C
        Range range;                              // +0x28
    };

    DebugOptions();                           // 0x006F8A80
    DebugOptions(const DebugOptions &other);  // 0x005E5C20
    virtual ~DebugOptions();                  // 0x006F9CE0
    float *GetSliderRange(const ECBase::ECString *name); // 0x006F87A0
    void LoadFromDragonAgeIni();              // 0x006F9F60
    void SaveToDragonAgeIni();                // 0x005BDCF0 (folded no-op)
    static ECBase::ECString s_iniSectionName; // 0x00C35CB0

    SmartData::Attribute<bool> enableDebugHelpers;                   // +0x058
    SmartData::Attribute<bool> showConversationResponsesImmediately; // +0x068
    SmartData::Attribute<bool> skipCharGen;                          // +0x078
    SmartData::Attribute<bool> suppressWarningPopups;                // +0x088
    SmartData::Attribute<bool> enableController;                     // +0x098
    SmartData::Attribute<float> delayCameraLookTime;                 // +0x0A8
    SmartData::Attribute<float> delayCameraLookOffset;               // +0x0B8
    SmartData::Attribute<bool> disableItemGrouping;                  // +0x0C8
    SmartData::Attribute<int> screenEdgePanningPixels;               // +0x0D8
    SmartData::Attribute<bool> charCreatorCharGen;                   // +0x0E8
    SmartData::Attribute<bool> showLocStringIDs;                     // +0x0F8
    SmartData::Attribute<bool> disableGUICaching;                    // +0x108
    SmartData::Attribute<bool> disableCutscenes;                     // +0x118
    SmartData::Attribute<bool> stfu;                                 // +0x128
    SmartData::Attribute<bool> disableSoundOcclusion;                // +0x138
    SmartData::Attribute<bool> disableMovies;                        // +0x148
    SmartData::Attribute<bool> enableOcclusionCulling;               // +0x158
    SmartData::Attribute<bool> enableCharacterLightRig;              // +0x168
    SmartData::Attribute<bool> enableAnimation;                      // +0x178
    SmartData::Attribute<bool> enableFullPixelShaders;               // +0x188
    SmartData::Attribute<bool> enableTrees;                          // +0x198
    SmartData::Attribute<bool> enableAdaptiveLod;                    // +0x1A8
    SmartData::Attribute<ECBase::ECString> defaultSubmissionQueue;   // +0x1B8
    SmartData::Attribute<bool> forceTextureMemoryLimit;              // +0x1E0
    SmartData::Attribute<bool> enableDefaultPoolTextures;            // +0x1F0
    SmartData::Attribute<bool> showRawFormattingTags;                // +0x200
    SmartData::Attribute<bool> useTestServer;                        // +0x210
    SmartData::Attribute<bool> enableQuickSaveLoadWhileDebugging;    // +0x220
    SmartData::Attribute<bool> suppressPartyActionDisplay;           // +0x230
    SmartData::Attribute<bool> useOptimizedPhysics;                  // +0x240
    SmartData::Attribute<bool> enablePlasmaLogging;                  // +0x250
    SmartData::Attribute<bool> forceTrainingTutorials;               // +0x260
    SliderRangeMap sliderRanges;                                     // +0x270
    SmartData::SmartObject obj2A0;                                   // +0x2A0
};

typedef char DebugOptions_size_check[sizeof(DebugOptions) == 0x2F8 ? 1 : -1];
typedef char DebugOptions_sliderRanges_off[offsetof(DebugOptions, sliderRanges) == 0x270 ? 1 : -1];
typedef char DebugOptions_obj2A0_off[offsetof(DebugOptions, obj2A0) == 0x2A0 ? 1 : -1];
