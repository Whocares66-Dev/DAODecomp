// Candidate for 0x007DC580 EC::Cutscene::Actor::ActionJumpToPlace::ActionJumpToPlace.

#include <intrin.h>
#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Isolate legacy companion declarations that overlap the verified headers.
#define vector ActionVector
#define TemplateView ActionTemplateView
#define StructReader ActionStructReader
#define ListReader ActionListReader
// Supply the nested derived-class declaration missing from Actor's header.
#define SnapToWalkmesh(position) SnapToWalkmesh(position); class ActionJumpToPlace
#include "EC/Cutscene/Actor/Action.h"  // verified class header (tools/adopt.py)
#undef SnapToWalkmesh
#undef ListReader
#undef StructReader
#undef TemplateView
#undef vector
#define TemplateView StructReaderTemplateView
#define wstring StructReaderWString
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef wstring
#undef TemplateView
extern int DAT_00adef14;

class EC::Cutscene::Actor::ActionJumpToPlace : public EC::Cutscene::Actor::Action {
public:
    ActionJumpToPlace(void* gffStruct, void* actor);
    virtual ~ActionJumpToPlace();
    virtual void Update(float dt, float tLocal);
    virtual void OnBind();
    std::wstring name28;
    std::wstring name44;
    unsigned char f60;
    char pad61[0xf];
    float f70;
    float f74;
    float f78;
    float f7c;
    float f80;
    float f84;
    float f88;
    float f8c;
};

// FUNCTION: 0x007DC580
EC::Cutscene::Actor::ActionJumpToPlace::ActionJumpToPlace(void* gffStruct, void* actor)
    : EC::Cutscene::Actor::Action((Gff4::ActionStructReader*)gffStruct, (EC::Cutscene::Actor*)actor)
{
    int buf[4];
    Gff4::StructReader* sr = (Gff4::StructReader*)gffStruct;
    this->f70 = 0.0f;
    this->f74 = 0.0f;
    this->f78 = 0.0f;
    this->f80 = 0.0f;
    this->f84 = 0.0f;
    this->f88 = 0.0f;
    this->f8c = 1.0f;
    actor = &DAT_00adef14;
    void* field = ((Gff4::TemplateView*)sr->GetTemplateView(buf))->FindFieldById(1);
    ((ECBase::ECString*)&this->name28)->Assign((const wchar_t*)sr->ReadStringPtr(field, &actor));
    actor = &DAT_00adef14;
    field = ((Gff4::TemplateView*)sr->GetTemplateView(buf))->FindFieldById(0x15cc);
    ((ECBase::ECString*)&this->name44)->Assign((const wchar_t*)sr->ReadStringPtr(field, &actor));
    this->f60 = 0;
}
