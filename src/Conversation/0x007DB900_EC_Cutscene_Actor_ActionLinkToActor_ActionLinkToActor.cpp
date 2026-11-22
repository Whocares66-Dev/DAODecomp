#include <intrin.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)

// Isolate the StructReader header's legacy companion declaration.
// Add the default string constructor used by this action without changing storage.
#define TemplateView StructReaderTemplateView
#define throw() throw(); wstring()
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef throw
#undef TemplateView

// Keep the adopted reader and view as the authoritative declarations.
#define TemplateView ActionTemplateView
#define StructReader ActionStructReader
#define ListReader ActionListReader
#define SnapToWalkmesh(position) SnapToWalkmesh(position); class ActionLinkToActor
#include "EC/Cutscene/Actor/Action.h"  // verified class header (tools/adopt.py)
#undef SnapToWalkmesh
#undef ListReader
#undef StructReader
#undef TemplateView

class EC::Cutscene::Actor::ActionLinkToActor : public EC::Cutscene::Actor::Action {
public:
    ActionLinkToActor(Gff4::StructReader* gffStruct, Actor* actor);
    virtual ~ActionLinkToActor();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void CollectDependencies(void* actorList);
    void Unlink();
private:
    int actorId;           // +0x28
    std::wstring name;     // +0x2c
    bool flag48;           // +0x48
    bool flag49;           // +0x49
    int field4C;           // +0x4c
};

// FUNCTION: 0x007DB900
EC::Cutscene::Actor::ActionLinkToActor::ActionLinkToActor(Gff4::StructReader* gffStruct, Actor* actor)
    : Action((Gff4::ActionStructReader*)gffStruct, actor)
{
    int buf[4];
    Gff4::StructReader* reader = gffStruct;
    actor = 0;
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(buf))->FindFieldById(0x15fe);
    actorId = reader->ReadDword((unsigned int*)field, (unsigned int*)&actor);
    actor = 0;
    field = ((Gff4::TemplateView*)reader->GetTemplateView(buf))->FindFieldById(0x15ff);
    field4C = reader->ReadDword((unsigned int*)field, (unsigned int*)&actor);
    *(unsigned char*)&actor = 0;
    field = ((Gff4::TemplateView*)reader->GetTemplateView(buf))->FindFieldById(0x1604);
    flag49 = reader->ReadByte(field, (unsigned char*)&actor) != 0;
    *(unsigned char*)&actor = 0;
    field = ((Gff4::TemplateView*)reader->GetTemplateView(buf))->FindFieldById(0x1605);
    flag48 = reader->ReadByte(field, (unsigned char*)&actor) != 0;
}
