namespace Gff4 {
struct TypeWord {
    unsigned int value;
    TypeWord(unsigned int v) : value(v) {}
    TypeWord(const TypeWord& o) : value(o.value) {}
};
struct Template {
    void AddField(unsigned int id, TypeWord typeWord);
};
}

class CCObject {
public:
    static void __cdecl SaveSchema_IdTagPosition(void* builder, int arg2);
    static void __cdecl SaveSchema_TemplateResRef(void* builder, int unused);
    static void __cdecl SaveSchema_Plot(void* builder, int unused);
    static void __cdecl SaveSchema_ScriptVarTable(void* builder, int unused);
    static void __cdecl SaveSchema_EffectList(void* builder, int unused);
};

class CCItem {
public:
    static void __cdecl SaveSchema(Gff4::Template* schema, void* arg2);
};

// FUNCTION: 0x007570F0
void __cdecl CCItem::SaveSchema(Gff4::Template* schema, void* arg2)
{
    CCObject::SaveSchema_IdTagPosition(schema, (int)arg2);
    CCObject::SaveSchema_TemplateResRef(schema, (int)arg2);
    CCObject::SaveSchema_Plot(schema, (int)arg2);
    CCObject::SaveSchema_ScriptVarTable(schema, (int)arg2);
    CCObject::SaveSchema_EffectList(schema, (int)arg2);
    schema->AddField(0x3f60, 0);
    schema->AddField(0x3f67, 0);
    schema->AddField(0x3ea, 5);
    schema->AddField(0x3f3, 4);
    schema->AddField(0x3fc, 5);
    schema->AddField(0x3f5, 0x80000005);
    schema->AddField(0x3f6, 0x80000005);
    schema->AddField(0x3f7, 0x80000005);
    schema->AddField(0x3fa, 0x80000005);
    schema->AddField(0x3f69, 5);
    schema->AddField(0x3f6a, 4);
    schema->AddField(0x3fb, 0x8000000e);
    schema->AddField(0x3f61, 0);
    schema->AddField(0x3fd, 5);
    schema->AddField(0x3e9, 5);
    schema->AddField(0x3f64, 0);
    schema->AddField(0x3f65, 0);
    schema->AddField(0x3f66, 5);
    schema->AddField(0x3f68, 0);
    schema->AddField(0x3f6d, 0);
}
