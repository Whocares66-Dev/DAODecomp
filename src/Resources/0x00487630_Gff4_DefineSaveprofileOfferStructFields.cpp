#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


class Template {
public:
    void AddField(unsigned int id, TypeWord typeWord);
};

// FUNCTION: 0x00487630
void __stdcall DefineSaveprofileOfferStructFields(Template* builder, void* file)
{
    builder->AddField(0x65f6, TypeWord(0xe));
    builder->AddField(0x65f7, TypeWord(0));
}
}
