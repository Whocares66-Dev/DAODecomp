#include "CurrentActionQueue.h"
#include "Core/ListQueue.h"
#include <string.h>
#include "Gff4/TypeWord.h"
#include "SubAction.h"
#include "Command.h"
#include "Gff4/RootedFile.h"
#include <vector>
#include "Gff4/Template.h"

#undef TypeWord

static __forceinline void AddSaveField(Gff4::Template& tmpl, unsigned int id, unsigned int word)
{
    tmpl.AddField(id, Gff4::FieldType(word));
}

namespace Core {
struct List {
    void ListRemoveValue(const unsigned int* value);
};
}


// FUNCTION: 0x00745240
void CurrentActionQueue::RemoveSubAction(void* command)
{
    subActions.ListRemoveValue((SubAction *const *)((const unsigned int*)&command));
}

// From src/Game/0x00745AE0_CurrentActionQueue_CurrentActionQueue.cpp
// FUNCTION: 0x00745AE0
CurrentActionQueue::CurrentActionQueue() : subActions(0)
{
    command = 0;
    clearedWhileRunning = 0;
    running = 0;
}

// From src/Save/0x00746770_CurrentActionQueue_BuildSaveTemplate.cpp
// FUNCTION: 0x00746770
int __cdecl CurrentActionQueue::BuildSaveTemplate(void* builder)
{
    Gff4::Template tmpl(0x31514143);
    AddSaveField(tmpl, 0x4150, Command::BuildSaveTemplate(builder) | 0x60000000);
    AddSaveField(tmpl, 0x415a, SubAction::BuildSaveTemplate(builder) | 0xc0000000);
    return static_cast<Gff4::RootedFile*>(builder)->AddTemplate(&tmpl);
}
