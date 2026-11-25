#pragma once
// Drafted by tools/gen_headers.py for GuiExternal: verify and fix; every line is from what matched files prove.
// sizeof 0x1 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
class GFxArg; class GFxValue; class GuiCreatureRef; class GuiItemRef; class GuiMovie; class TelemetryInfo; class TokenInfo;

class GuiExternal {
public:
    static void AbilityExists(GuiMovie* movie, const GFxValue* v, unsigned flag);  // 0x0051D130
    static void AddTokenObserver(GuiMovie* movie, const TokenInfo* info);  // 0x0051CD50
    static void AddTokenObserverWithID(GuiMovie* movie, const GFxValue* args, unsigned argc);  // 0x0051CEA0
    static void* BuildSendMessage(void* out, void* args, unsigned int count);  // 0x00524E30
    static void CanLevelUpFromCharacterSheet(GuiMovie* movie, const double* arg, int mode);  // 0x00713FE0
    // the argument is a GFxValue: its string is read at +8 (0x0051C7A3; GFxValue::Value.pString) when the count is 1 (0x0051C78F)
    static void FilterKeyboardInput(int unused, const GFxValue* args, int argc);  // 0x0051C760
    static void GetAbilityAttributes(GuiMovie* movie, const TokenInfo* info);  // 0x00714570
    static void GetCurrentModuleName(GuiMovie* movie);  // 0x0051EE10
    static void GetGender(GuiMovie* movie, const GuiCreatureRef* ref, unsigned int count);  // 0x007140C0
    static void GetItemAttributes(GuiMovie* movie, const GuiItemRef* ref);  // 0x007141F0
    static void GetMainModuleName(GuiMovie* movie, const GuiItemRef* ref, unsigned int flag);  // 0x0051EF50
    static void GetNumber(GuiMovie* movie, const GFxValue* args, int argc);  // 0x0051CFD0
    int GetString();  // 0x0051EE00
    static void GetValue(GuiMovie* movie, const GFxArg* arg, int mode);  // 0x0051EC60
    static void IgnoreItemRequirements(GuiMovie* movie, const GuiItemRef* ref, int flag);  // 0x00713F00
    static void ReplaceDesignerTags(GuiMovie* movie, const GFxValue* args, unsigned argc);  // 0x0051F2F0
    static void SendMessage(GuiMovie* movie, const GFxValue* args, unsigned count);  // 0x0051C800
    static void SendTelemetryInfo(int p1, TelemetryInfo* info, int mode);  // 0x0051C660

    char pad_0000[0x1];  // +0x0 to the end, nothing proves a field
};
typedef char GuiExternal_size[sizeof(GuiExternal) == 0x1 ? 1 : -1];
