#pragma once
#include "NoWinClassMacros.h"
#include <stddef.h>
#include <vector>
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "SmartData/NamedMemberLookup.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

class InputWord;
class LocString;
class DisableKeyRemappingMessage;
class EnableKeyRemappingMessage;
class RawInputMessage;

namespace Eclipse
{
// sizeof 0xE8 (proven-class-sizes). GroupedInputs (sizeof 0x13C) is nested
// here.
class GroupedInputMappings : public SmartData::SmartObject
{
  public:
    typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                 SmartData::ObserverNotification>
        BoolAttr;
    typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                 SmartData::ObserverNotification>
        StringAttr;

    struct Mapping
    { // sizeof 8
        union {
            bool isMapper;
            unsigned int key;
        };
        union {
            unsigned int mappingIndex;
            int inputIndex;
            unsigned int state;
        };
    };

    // One action of the key remapping UI. sizeof 0x13C.
    class GroupedInputs : public SmartData::SmartObject
    {
      public:
        virtual ~GroupedInputs(); // slot 4, 0x008940B0
        GroupedInputs(const ECBase::ECString &p, LocString *text, bool valid,
                      bool hidden);                            // 0x00894140
        void AddInputBindingEntries(int *index0, int *index1); // 0x008944E0
        void AddMapperEntries(const unsigned int *first,
                              const unsigned int *second); // 0x00894490
        int *GetKeyWord(int *out, int slot);               // 0x00893810
        ECBase::ECString GetName();                        // 0x008927F0
        bool IsKeyValid(unsigned int *key);                // 0x00893840
        void SetKey(const InputWord &word, int slot);      // 0x00893A40

        BoolAttr field58;                              // +0x58
        BoolAttr field68;                              // +0x68
        StringAttr field78;                            // +0x78
        StringAttr fieldA0;                            // +0xA0
        StringAttr fieldC8;                            // +0xC8
        ECBase::ECDynArray<Mapping> firstKeyMappings;  // +0xF0
        ECBase::ECDynArray<Mapping> secondKeyMappings; // +0x100
        unsigned int keyWord0;                         // +0x110
        unsigned int keyWord1;                         // +0x114
        bool anyMappingValid;                          // +0x118
        bool hiddenFromIni;                            // +0x119
        char pad11A[2];
        ECBase::ECString name;   // +0x11C
        unsigned int keysToSave; // +0x138
    };

    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE()         // StaticClassInfo 0x00892790
    virtual Messages::ClassInfo *GetClassInfo(); // 0x00894B70
    virtual SmartData::SmartObject *Clone();     // 0x008952A0
    virtual int RegisterClass();                 // 0x00895310
    virtual void RegisterMessageHandlers();      // 0x00895270
    virtual ~GroupedInputMappings();             // slot 4, 0x00895110

    GroupedInputMappings();                                  // 0x00895330
    GroupedInputMappings(const GroupedInputMappings &other); // 0x008951B0
    static GroupedInputMappings *Get();                      // 0x00895DC0
    void AddAction(void *key, int a, int b, int c);          // 0x00894530
    void AddAction(const ECBase::ECString &key, const LocString &desc, bool valid,
                   bool hidden);                                   // 0x00894530
    void AddInputMapping(const ECBase::ECString &name, int input); // 0x00894C40
    void AddInputMapping(const ECBase::ECString &name,
                         const unsigned int &input); // 0x00894C40
    void AddMapping(const ECBase::ECString &name, unsigned int *state, ECBase::ECString *text,
                    bool *flag); // 0x00894BB0
    void AddMapping(const ECBase::ECString &name, unsigned int *state, const ECBase::ECString &text,
                    const bool &flag); // 0x00894BB0
    void AddMapperEntry(const unsigned int &key, const unsigned int &state, const ECBase::ECString &text,
                        const bool &flag);                                                     // 0x00892820
    void BindWithModifierVariants(const InputWord &key, const int &input, bool withModifiers); // 0x00892850
    void BindPairWithModifierVariants(const InputWord &first, const InputWord &second, const int &input,
                                      bool withModifiers);                                  // 0x00892DC0
    void AddBinding(const InputWord &key, const int &input);                                // 0x008937D0
    void AddBindingPair(const InputWord &first, const InputWord &second, const int &input); // 0x008937F0
    void ClearKeys();                                                                       // 0x00893D70
    GroupedInputs *GetAction(ECBase::ECString key);                                         // 0x00894630
    void *GetKeyText(const ECBase::ECString &name);                                         // 0x00894710
    bool HandleMessage_DisableKeyRemappingMessage(void *msg);                               // 0x00894880
    bool HandleMessage_EnableKeyRemappingMessage(void *msg);                                // 0x008947F0
    bool HandleRawInput(unsigned int param);                                                // 0x00894ED0
    void RegisterHandler_DisableKeyRemappingMessage();                                      // 0x00894970
    void RegisterHandler_EnableKeyRemappingMessage();                                       // 0x008948F0
    void RegisterHandler_RawInputMessage();                                                 // 0x00895090
    bool SetKey(const ECBase::ECString &key, unsigned int *id, int value,
                bool flag);                                // 0x00894CC0
    void LoadFromConfig(const ECBase::ECString &fileName); // 0x00895580
    void SaveToConfig(const ECBase::ECString &fileName);   // 0x00895980
    ECBase::ECString TakeKey(int *key);                    // 0x00893BA0

    // +0x58: the actions by name (GetAction 0x00894630: GetMemberId, HasMember,
    // FindMember on this+0x58)
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                         SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        attrMap;
    StringAttr attrString;                       // +0x94
    ECBase::ECString name;                       // +0xBC
    ECBase::ECDynArray<GroupedInputs *> actions; // +0xD8

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h).
  public:
    bool HandleMessage(const ::DisableKeyRemappingMessage &message);
    bool HandleMessage(const ::EnableKeyRemappingMessage &message);
    bool HandleMessage(const ::RawInputMessage &message);
};
} // namespace Eclipse
typedef char GroupedInputMappings_size[sizeof(Eclipse::GroupedInputMappings) == 0xE8 ? 1 : -1];
typedef char GroupedInputs_size[sizeof(Eclipse::GroupedInputMappings::GroupedInputs) == 0x13C ? 1 : -1];
typedef char GroupedInputMappings_name[offsetof(Eclipse::GroupedInputMappings, name) == 0xBC ? 1 : -1];
typedef char GroupedInputMappings_attr[offsetof(Eclipse::GroupedInputMappings, attrString) == 0x94 ? 1 : -1];
typedef char GroupedInputMappings_attrMap[offsetof(Eclipse::GroupedInputMappings, attrMap) == 0x58 ? 1 : -1];
