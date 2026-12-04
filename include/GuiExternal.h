#pragma once
// Drafted by tools/gen_headers.py for GuiExternal: verify and fix; every line
// is from what matched files prove. sizeof 0x1 (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#ifdef SendMessage
#undef SendMessage
#endif

#include "Messages/Message.h"

class GFxValue;
class GuiMovie;
namespace Messages
{
class MessageReceiver;
} // namespace Messages

class GuiExternal
{
    struct SendMessageResult
    {
        Messages::MessageReceiver *receiver;
        Messages::Message *message;
        // Built in the caller's return slot before the locals are destroyed
        // (BuildSendMessage 0x00524F2E stores both words through the hidden
        // pointer, then runs the string destructors).
        __forceinline SendMessageResult(Messages::MessageReceiver *r, Messages::Message *m) : receiver(r), message(m)
        {
        }
        __forceinline ~SendMessageResult()
        {
            delete message;
        }
    };

  public:
    static void AbilityExists(GuiMovie *movie, const GFxValue *v,
                              unsigned flag); // 0x0051D130
    static void AddTokenObserver(GuiMovie *movie,
                                 const GFxValue *args); // 0x0051CD50
    static void AddTokenObserverWithID(GuiMovie *movie, const GFxValue *args,
                                       unsigned argc); // 0x0051CEA0
    static SendMessageResult BuildSendMessage(const GFxValue *args,
                                              unsigned int count); // 0x00524E30
    static void CanLevelUpFromCharacterSheet(GuiMovie *movie, const GFxValue *args,
                                             int mode); // 0x00713FE0
    // the argument is a GFxValue: its string is read at +8 (0x0051C7A3;
    // GFxValue::Value.pString) when the count is 1 (0x0051C78F)
    static void FilterKeyboardInput(int unused, const GFxValue *args,
                                    int argc); // 0x0051C760
    static void GetAbilityAttributes(GuiMovie *movie,
                                     const GFxValue *args); // 0x00714570
    static void GetCurrentModuleName(GuiMovie *movie);      // 0x0051EE10
    static void GetGender(GuiMovie *movie, const GFxValue *args,
                          unsigned int count); // 0x007140C0
    static void GetItemAttributes(GuiMovie *movie,
                                  const GFxValue *args); // 0x007141F0
    static void GetMainModuleName(GuiMovie *movie, const GFxValue *args,
                                  unsigned int flag); // 0x0051EF50
    static void GetNumber(GuiMovie *movie, const GFxValue *args,
                          int argc); // 0x0051CFD0
    static void GetString(GuiMovie *movie, const GFxValue *args,
                          int mode); // 0x0051EE00
    static void GetValue(GuiMovie *movie, const GFxValue *args,
                         int mode); // 0x0051EC60
    static void IgnoreItemRequirements(GuiMovie *movie, const GFxValue *args,
                                       int flag); // 0x00713F00
    static void ReplaceDesignerTags(GuiMovie *movie, const GFxValue *args,
                                    unsigned argc); // 0x0051F2F0
    static void SendMessage(GuiMovie *movie, const GFxValue *args,
                            unsigned count); // 0x0051C800
    static void SendTelemetryInfo(int unused, const GFxValue *args,
                                  int mode); // 0x0051C660

    char pad_0000[0x1]; // +0x0 to the end, nothing proves a field
};
typedef char GuiExternal_size[sizeof(GuiExternal) == 0x1 ? 1 : -1];
