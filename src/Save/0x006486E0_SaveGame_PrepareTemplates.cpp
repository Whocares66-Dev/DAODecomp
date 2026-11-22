// These two declarations are present in the registry and lookup implementations,
// but are missing from the corresponding class headers.
#define baseAsCleared baseAsCleared; static int s_saveTemplate
#include "CreaturePropertyAttribute.h"
#undef baseAsCleared

#define File() File(); int FindTemplateByLabel(unsigned int label)
#include "Gff4/RootedFile.h"
#undef File

// CAIEvent.h supplies its own partial registry declaration.
#define RootedFile EventRegistryDeclaration
#include "CAIEvent.h"
#undef RootedFile

// Keep the depletable header's private copies of the base declarations local
// to that hierarchy. Only its static template ID is used here.
#define DerivedFunctionality DepletableDerivedFunctionality
#define CreatureProperty DepletablePropertyBase
#define CreaturePropertySimple DepletableSimpleBase
#define CreaturePropertyAttribute DepletableAttributeBase
#include "CreaturePropertyDepletable.h"
#undef CreaturePropertyAttribute
#undef CreaturePropertySimple
#undef CreatureProperty
#undef DerivedFunctionality
void operator_delete(void* p);

class CCTrigger { public: static int s_saveTemplate; };
class CCTriggerTrap { public: static int s_saveTemplate; };
class CCTriggerAreaTransition { public: static int s_saveTemplate; };
class CCTriggerAudioReverb { public: static int s_dataClass; };
class CCTriggerAudioVolume { public: static int s_dataClass; };
class CCTriggerAudioMusicVolume { public: static int s_dataClass; };
int g_scriptVarTemplateSVI1;
int g_scriptVarTemplateSVF1;
int g_scriptVarTemplateSVS1;
int g_scriptVarTemplateSVO1;
int g_scriptVarTemplateSVR1;

class SaveGame {
public:
    bool PrepareTemplates();
    Gff4::BlockRef* GetVersionStruct(void* outHandle);
    unsigned char BuildRootTemplate(void* file);
    char pad0[0x10];
    Gff4::RootedFile* saveFile;
    Gff4::RootedFile* metaFile;
    static int s_areaTemplate;
};
int SaveGame::s_areaTemplate;

// FUNCTION: 0x006486E0
bool SaveGame::PrepareTemplates()
{
    bool ok = true;
    if (saveFile != 0) {
        unsigned int local_c[3];
        unsigned int local_10 = 0;
        int n = GetVersionStruct(local_c)->GetRawDword(0x4183, &local_10);
        if (n >= 1) {
            if (BuildRootTemplate(saveFile) == 0) {
                Gff4::RootedFile* f = saveFile;
                if (f != 0) {
                    f->Gff4::RootedFile::~RootedFile();
                    operator_delete(f);
                    saveFile = 0;
                }
                ok = false;
            }
        }
        else {
            SaveGame::s_areaTemplate = saveFile->FindTemplateByLabel(0x31455241);
            CreaturePropertySimple::s_saveTemplate = saveFile->FindTemplateByLabel(0x4c504d53);
            CreaturePropertyAttribute::s_saveTemplate = saveFile->FindTemplateByLabel(0x52545441);
            CreaturePropertyDepletable::s_saveTemplate = saveFile->FindTemplateByLabel(0x544c5044);
            CAIEvent::s_saveTemplateBase = saveFile->FindTemplateByLabel(0x53414245);
            CAIEvent::s_saveTemplateScript = saveFile->FindTemplateByLabel(0x52435345);
            CCTrigger::s_saveTemplate = saveFile->FindTemplateByLabel(0x52475254);
            CCTriggerTrap::s_saveTemplate = saveFile->FindTemplateByLabel(0x50545254);
            CCTriggerAreaTransition::s_saveTemplate = saveFile->FindTemplateByLabel(0x54415254);
            CCTriggerAudioReverb::s_dataClass = saveFile->FindTemplateByLabel(0x52415254);
            CCTriggerAudioVolume::s_dataClass = saveFile->FindTemplateByLabel(0x56415254);
            CCTriggerAudioMusicVolume::s_dataClass = saveFile->FindTemplateByLabel(0x4d415254);
            g_scriptVarTemplateSVI1 = saveFile->FindTemplateByLabel(0x31495653);
            g_scriptVarTemplateSVF1 = saveFile->FindTemplateByLabel(0x31465653);
            g_scriptVarTemplateSVS1 = saveFile->FindTemplateByLabel(0x31535653);
            g_scriptVarTemplateSVO1 = saveFile->FindTemplateByLabel(0x314f5653);
            g_scriptVarTemplateSVR1 = saveFile->FindTemplateByLabel(0x31525653);
        }
    }
    return ok;
}
