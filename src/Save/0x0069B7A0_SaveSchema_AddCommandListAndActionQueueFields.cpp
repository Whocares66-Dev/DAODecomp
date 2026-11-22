#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
namespace Command {
int __cdecl BuildSaveTemplate(void* builder);
}

namespace CurrentActionQueue {
int __cdecl BuildSaveTemplate(void* builder);
}

class SaveSchema {
public:
    static void __cdecl AddCommandListAndActionQueueFields(Gff4::Template* builder, void* arg);
};

// FUNCTION: 0x0069B7A0
void __cdecl SaveSchema::AddCommandListAndActionQueueFields(Gff4::Template* builder, void* arg)
{
    typedef void (Gff4::Template::*AddFieldWord)(unsigned int, Gff4::TypeWord);
    typedef void (Gff4::Template::*AddFieldType)(unsigned int, Gff4::FieldType);
    AddFieldType addField = &Gff4::Template::AddField;
    unsigned int v = Command::BuildSaveTemplate(arg);
    (builder->*reinterpret_cast<AddFieldWord>(addField))(0x4151, Gff4::TypeWord(v | 0xc0000000));
    v = CurrentActionQueue::BuildSaveTemplate(arg);
    (builder->*reinterpret_cast<AddFieldWord>(addField))(0x4164, Gff4::TypeWord(v | 0x40000000));
}
