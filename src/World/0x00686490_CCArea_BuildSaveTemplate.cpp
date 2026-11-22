#include <string.h>
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
// Isolate the legacy declarations from the verified standard-library types.
#define vector RootedFileVector
#define TypeWord RootedFileTypeWord
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#undef TypeWord
#undef vector
#include <vector>
// Complete the inline operations omitted from the verified declarations.
#define end end; void _Tidy() throw(); ~vector() throw() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } __forceinline FieldType(unsigned int v) : value(v) {} __forceinline FieldType(const FieldType& t) : value(t.value) {} bool HeaderFlag()
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
#undef Z
#undef Flag
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }

__forceinline void AddFieldInline(Gff4::Template& local, unsigned int id, unsigned int value) {
    local.AddField(id, Gff4::FieldType(value));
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
    AddFieldInline(local, 1, 0xe);
    AddFieldInline(local, 0x17, 4);
    ScriptVariableTable::DefineSaveStruct(&local, definition_arg);
    EffectsHolder::AddEffectListField(&local, definition_arg);
    AddFieldInline(local, 0x3e8b, SaveSchema::MakeCRE1Template(definition_arg) | 0xc0000000);
    AddFieldInline(local, 0x3e94, 5);
    AddFieldInline(local, 0x3e8a, CCPlaceable::BuildSaveTemplate(definition_arg) | 0xc0000000);
    CCTrigger::RegisterSaveStruct(definition_arg);
    CCTriggerTrap::RegisterSaveStruct(definition_arg);
    CCTriggerAreaTransition::RegisterSaveStruct(definition_arg);
    CCTriggerAudioReverb::RegisterSaveStruct(definition_arg);
    CCTriggerAudioVolume::RegisterSaveStruct(definition_arg);
    CCTriggerAudioMusicVolume::RegisterSaveStruct(definition_arg);
    AddFieldInline(local, 0x3e8c, 0xa000ffff);
    AddFieldInline(local, 0x3e8d, SaveSchema::MakeAOE1Template(definition_arg) | 0xc0000000);
    AddFieldInline(local, 0x3e8f, (unsigned int)SaveSchema::MakeWPT1Template(definition_arg) | 0xc0000000);
    AddFieldInline(local, 0x3e91, SaveSchema::MakeSTO1Template(definition_arg) | 0xc0000000);
    AddFieldInline(local, 0x3e93, CCSoundObject::SaveTemplate(definition_arg) | 0xc0000000);
    AddFieldInline(local, 0x3e90, 0x80000000);
    AddFieldInline(local, 0x3e92, 0x80000005);
    return SaveGame::s_areaTemplate = (void*)((Gff4::RootedFile*)definition_arg)->AddTemplate(&local);
}
