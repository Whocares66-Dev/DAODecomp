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

class CCTrigger {
public:
    static void __cdecl DefineSaveStruct(void* templ, void* registry);
};

class CCTriggerAudioMusicVolume : public CCTrigger {
public:
    static void __cdecl DefineSaveStruct(void* templ, void* registry);
};

// FUNCTION: 0x0079B990
void __cdecl CCTriggerAudioMusicVolume::DefineSaveStruct(void* templ, void* registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    ((Gff4::Template*)templ)->AddField(0x3ef1, Gff4::FieldType(5));
    ((Gff4::Template*)templ)->AddField(0x3ef2, Gff4::FieldType(5));
    ((Gff4::Template*)templ)->AddField(0x3ef3, Gff4::FieldType(8));
    ((Gff4::Template*)templ)->AddField(0x3ef4, Gff4::FieldType(8));
}
