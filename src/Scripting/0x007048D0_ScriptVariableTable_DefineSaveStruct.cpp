#include <string.h>
// Keep the rooted-file header's minimal vector separate from the STL declaration.
#define vector RootedVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Supply the inline operations omitted from the verified template declaration.
#include "Gff4/Template.h"


__forceinline void AddFieldInline(Gff4::Template& t, unsigned int id, unsigned int v) { t.AddField(id, Gff4::FieldType(v)); }

extern unsigned int g_scriptVarTemplateSVI1;
extern unsigned int g_scriptVarTemplateSVF1;
extern unsigned int g_scriptVarTemplateSVS1;
extern unsigned int g_scriptVarTemplateSVO1;
extern unsigned int g_scriptVarTemplateSVR1;

class ScriptVariableTable {
public:
    static void DefineSaveStruct(void* builder, void* registry);
};

// FUNCTION: 0x007048D0
void ScriptVariableTable::DefineSaveStruct(void* builder, void* registry)
{
    Gff4::Template svi(0x31495653);
    AddFieldInline(svi, 0x4269, 0xe);
    AddFieldInline(svi, 0x426b, 5);
    g_scriptVarTemplateSVI1 = ((Gff4::RootedFile*)registry)->AddTemplate(&svi);

    Gff4::Template svf(0x31465653);
    AddFieldInline(svf, 0x4269, 0xe);
    AddFieldInline(svf, 0x426b, 8);
    g_scriptVarTemplateSVF1 = ((Gff4::RootedFile*)registry)->AddTemplate(&svf);

    Gff4::Template svs(0x31535653);
    AddFieldInline(svs, 0x4269, 0xe);
    AddFieldInline(svs, 0x426b, 0xe);
    g_scriptVarTemplateSVS1 = ((Gff4::RootedFile*)registry)->AddTemplate(&svs);

    Gff4::Template svo(0x314f5653);
    AddFieldInline(svo, 0x4269, 0xe);
    AddFieldInline(svo, 0x426b, 4);
    g_scriptVarTemplateSVO1 = ((Gff4::RootedFile*)registry)->AddTemplate(&svo);

    Gff4::Template svr(0x31525653);
    AddFieldInline(svr, 0x4269, 0xe);
    AddFieldInline(svr, 0x426b, 0xe);
    g_scriptVarTemplateSVR1 = ((Gff4::RootedFile*)registry)->AddTemplate(&svr);

    AddFieldInline(*(Gff4::Template*)builder, 0x4268, 0xa000ffff);
}
