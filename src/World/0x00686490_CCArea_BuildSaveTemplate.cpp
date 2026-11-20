#include <string.h>

namespace std {
template<class T> class vector;
template<> class vector<void*> {
public:
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace Gff4 {
struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) : v(x) {}
    TypeWord(const TypeWord& o) : v(o.v) {}
};
struct Hdr {
    unsigned int id;
    int a, b, c;
    Hdr() { memset(this, 0, 16); }
};
class Template {
public:
    Hdr h;
    std::vector<void*> fields;
    Template(unsigned int i) : fields(0) { h.id = i; }
    void AddField(unsigned int id, TypeWord typeWord);
    void AddField(unsigned int id, unsigned int tw) { AddField(id, TypeWord(tw)); }
};

class RootedFile {
public:
    int AddTemplate(void* templateByValue);
};
}

namespace ScriptVariableTable {
void __cdecl DefineSaveStruct(void* a, void* b);
}

namespace EffectsHolder {
void __cdecl AddEffectListField(void* unused, void* builder);
}

namespace SaveSchema {
unsigned int __cdecl MakeCRE1Template(void* a);
unsigned int __cdecl MakeAOE1Template(void* a);
void* __cdecl MakeWPT1Template(void* a);
unsigned int __cdecl MakeSTO1Template(void* a);
}

class CCPlaceable {
public:
    static unsigned int __cdecl BuildSaveTemplate(void* registry);
};

class CCSoundObject {
public:
    static unsigned int __cdecl SaveTemplate(void* schema);
};

class CCTrigger { public: static void __cdecl RegisterSaveStruct(void* registry); };
class CCTriggerTrap { public: static void __cdecl RegisterSaveStruct(void* registry); };
class CCTriggerAreaTransition { public: static void __cdecl RegisterSaveStruct(void* registry); };
class CCTriggerAudioReverb { public: static void __cdecl RegisterSaveStruct(void* registry); };
class CCTriggerAudioVolume { public: static void __cdecl RegisterSaveStruct(void* registry); };
class CCTriggerAudioMusicVolume { public: static void __cdecl RegisterSaveStruct(void* registry); };

class SaveGame {
public:
    static void* s_areaTemplate;
};

class CCArea {
public:
    static void* __cdecl BuildSaveTemplate(void* definition_arg);
};

// FUNCTION: 0x00686490
void* __cdecl CCArea::BuildSaveTemplate(void* definition_arg)
{
    Gff4::Template local(0x31455241);
    local.AddField(1, 0xe);
    local.AddField(0x17, 4);
    ScriptVariableTable::DefineSaveStruct(&local, definition_arg);
    EffectsHolder::AddEffectListField(&local, definition_arg);
    local.AddField(0x3e8b, SaveSchema::MakeCRE1Template(definition_arg) | 0xc0000000);
    local.AddField(0x3e94, 5);
    local.AddField(0x3e8a, CCPlaceable::BuildSaveTemplate(definition_arg) | 0xc0000000);
    CCTrigger::RegisterSaveStruct(definition_arg);
    CCTriggerTrap::RegisterSaveStruct(definition_arg);
    CCTriggerAreaTransition::RegisterSaveStruct(definition_arg);
    CCTriggerAudioReverb::RegisterSaveStruct(definition_arg);
    CCTriggerAudioVolume::RegisterSaveStruct(definition_arg);
    CCTriggerAudioMusicVolume::RegisterSaveStruct(definition_arg);
    local.AddField(0x3e8c, 0xa000ffff);
    local.AddField(0x3e8d, SaveSchema::MakeAOE1Template(definition_arg) | 0xc0000000);
    local.AddField(0x3e8f, (unsigned int)SaveSchema::MakeWPT1Template(definition_arg) | 0xc0000000);
    local.AddField(0x3e91, SaveSchema::MakeSTO1Template(definition_arg) | 0xc0000000);
    local.AddField(0x3e93, CCSoundObject::SaveTemplate(definition_arg) | 0xc0000000);
    local.AddField(0x3e90, 0x80000000);
    local.AddField(0x3e92, 0x80000005);
    return SaveGame::s_areaTemplate = (void*)((Gff4::RootedFile*)definition_arg)->AddTemplate(&local);
}
