#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include <intrin.h>
#include "Gff4/TypeWord.h"
#include "EffectMatcherVector.h"
#include "EffectList.h"
#include "CCTriggerAreaTransition.h"
#include "Gff4/Template.h" // verified class header (tools/adopt.py)
#include <windows.h>
#include "Gff4/RootedFile.h" // verified class header (tools/adopt.py)
#include "Gff4/BlockRef.h"

class CResGFF {
public:
  unsigned short ReadFieldWORD(unsigned int *structHandle, char *label,
                               int *success, unsigned short defaultValue);
};

namespace Gff4 {}

// From src/World/0x0079B2C0_CCTriggerAreaTransition_CCTriggerAreaTransition.cpp
// FUNCTION: 0x0079B2C0
CCTriggerAreaTransition::CCTriggerAreaTransition() { this->loadScreenId = 0; }

// From src/World/0x0079B300_CCTriggerAreaTransition_GetDataClass.cpp
// FUNCTION: 0x0079B300
int CCTriggerAreaTransition::GetDataClass() { return s_saveTemplate; }

// From src/World/0x0079B930_CCTriggerAreaTransition_DefineSaveStruct.cpp
// FUNCTION: 0x0079B930
void __cdecl CCTriggerAreaTransition::DefineSaveStruct(void *templ,
                                                       void *registry) {
  CCTrigger::DefineSaveStruct(templ, registry);
  typedef void (Gff4::Template::*AddFieldMethod)(unsigned int, Gff4::FieldType);
  typedef void (Gff4::Template::*ConstructedFieldMethod)(unsigned int,
                                                         Gff4::FieldType);
  AddFieldMethod addField = &Gff4::Template::AddField;
  (((Gff4::Template *)templ)
       ->*reinterpret_cast<ConstructedFieldMethod>(addField))(
      0x3eee, Gff4::FieldType(5));
}

// From src/World/0x0079BB60_CCTriggerAreaTransition_RegisterSaveStruct.cpp
// FUNCTION: 0x0079BB60
void __cdecl CCTriggerAreaTransition::RegisterSaveStruct(void *registry) {
  Gff4::Template fr(0x54415254);
  CCTriggerAreaTransition::DefineSaveStruct(&fr, registry);
  CCTriggerAreaTransition::s_saveTemplate =
      ((Gff4::RootedFile *)registry)->AddTemplate(&fr);
}

// From src/World/0x00799970_CCTriggerAreaTransition_ReadFields.cpp
// FUNCTION: 0x00799970
int CCTriggerAreaTransition::ReadFields(CResGFF *a1, unsigned int *a2,
                                        unsigned int a3) {
  CCTrigger::ReadFields((CResGFF *)a1, (unsigned int *)a2, (unsigned int)a3);
  unsigned short v =
      ((CResGFF *)a1)
          ->ReadFieldWORD((unsigned int *)a2, "LoadScreenID", (int *)&a3, 0);
  this->loadScreenId = v;
  return 1;
}

// From src/World/0x00799F70_CCTriggerAreaTransition_SaveToStruct.cpp
// FUNCTION: 0x00799F70
void CCTriggerAreaTransition::SaveToStruct(void *saveStruct) {
  CCTrigger::SaveToStruct(saveStruct);
  unsigned int v = this->loadScreenId;
  ((Gff4::BlockRef *)saveStruct)->SetInt32(0x3eee, &v);
}
