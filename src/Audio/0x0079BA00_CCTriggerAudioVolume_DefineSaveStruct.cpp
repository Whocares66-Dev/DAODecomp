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

class CCTriggerAudioReverb {
public:
    static void __cdecl DefineSaveStruct(void* templ, void* registry);
};

class CCSoundObject {
public:
    static unsigned int __cdecl SaveTemplate(void* schema);
};

class CCTriggerAudioVolume : public CCTriggerAudioReverb {
public:
    static void __cdecl DefineSaveStruct(void* templ, void* registry);
};

// FUNCTION: 0x0079BA00
void __cdecl CCTriggerAudioVolume::DefineSaveStruct(void* templ, void* registry)
{
    CCTriggerAudioReverb::DefineSaveStruct(templ, registry);
    ((Gff4::Template*)templ)->AddField(0x3eef, Gff4::FieldType(CCSoundObject::SaveTemplate(registry) | 0xc0000000));
}
