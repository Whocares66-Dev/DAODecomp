#include <string.h>
#include "Gff4/TypeWord.h"
#include "SubAction.h"

// Command.h embeds partial declarations for other subsystems.
#define std CommandStd
#define BlockRef CommandBlockRef
#define CDataArrays CommandDataArrays
#define Template CommandTemplate
#define RootedFile CommandRootedFile
#include "Command.h"
#undef RootedFile
#undef Template
#undef CDataArrays
#undef BlockRef
#undef std

#define vector RootedFileVector
#define TypeWord RootedFileTypeWord
#include "Gff4/RootedFile.h"
#undef TypeWord
#undef vector

#include <vector>
// Restore cleanup on the field-vector specialization used by save templates.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } FieldType(unsigned int word) : value(word) {} FieldType(const FieldType& other) : value(other.value) {} bool HeaderFlag()
#include "Gff4/Template.h"
#undef Flag
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC((memset(&templateId, 0, 16), unkC)), fields(0)
{
    templateId = id;
}

static __forceinline void AddSaveField(Gff4::Template& tmpl, unsigned int id, unsigned int word)
{
    tmpl.AddField(id, Gff4::FieldType(word));
}

class CurrentActionQueue {
public:
    static int __cdecl BuildSaveTemplate(void* builder);
};

// FUNCTION: 0x00746770
int __cdecl CurrentActionQueue::BuildSaveTemplate(void* builder)
{
    Gff4::Template tmpl(0x31514143);
    AddSaveField(tmpl, 0x4150, Command::BuildSaveTemplate(builder) | 0x60000000);
    AddSaveField(tmpl, 0x415a, SubAction::BuildSaveTemplate(builder) | 0xc0000000);
    return static_cast<Gff4::RootedFile*>(builder)->AddTemplate(&tmpl);
}
