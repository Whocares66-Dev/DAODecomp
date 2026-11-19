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
class CScriptEvent {
public:
    static unsigned int __cdecl DefineSaveStruct(void* context);
};
class CAIEvent {
public:
    static void __cdecl DefineSaveStruct(void* templ, void* registry);
    static void __cdecl DefineScriptEventSaveStruct(void* templ, void* registry);
};
// FUNCTION: 0x0079C1B0
void __cdecl CAIEvent::DefineScriptEventSaveStruct(void* templ, void* registry)
{
    DefineSaveStruct(templ, registry);
    ((Gff4::Template*)templ)->AddField(0x410a, Gff4::FieldType(CScriptEvent::DefineSaveStruct(registry) | 0x40000000));
}
