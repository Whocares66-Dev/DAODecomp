#include "CCTriggerAudioReverb.h"
// Candidate for 0x0079B960 CCTriggerAudioReverb::DefineSaveStruct.

namespace Gff4 {
class FieldType {
public:
    unsigned int value;
    FieldType(unsigned int v) : value(v) {}
    FieldType(const FieldType& o) : value(o.value) {}
};

class Template {
public:
    void AddField(unsigned int id, FieldType typeWord);
};
}



// FUNCTION: 0x0079B960
void CCTriggerAudioReverb::DefineSaveStruct(void* templ, void* registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    ((Gff4::Template*)templ)->AddField(0x3eec, Gff4::FieldType(0xe));
}
