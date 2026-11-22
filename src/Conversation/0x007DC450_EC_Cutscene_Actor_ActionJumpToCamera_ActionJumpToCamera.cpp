// Keep the Windows SDK bit-test declarations distinct from intrin.h.
#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Isolate partial companion declarations supplied by the reader header.
#define TemplateView StructReaderTemplateView
#define wstring StructReaderWString
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef wstring
#undef TemplateView
// Isolate the Action header's legacy companion types.
#define vector ActionVector
#define TemplateView ActionTemplateView
#define StructReader ActionStructReader
#define ListReader ActionListReader
#define SnapToWalkmesh(position) SnapToWalkmesh(position); class ActionJumpToCamera
#include "EC/Cutscene/Actor/Action.h"  // verified class header (tools/adopt.py)
#undef SnapToWalkmesh
#undef ListReader
#undef StructReader
#undef TemplateView
#undef vector

extern int DAT_00adef14;
extern float DAT_00adef18;

struct Tmp {
    int d[4];
    ~Tmp() {}
};

class EC::Cutscene::Actor::ActionJumpToCamera : public EC::Cutscene::Actor::Action {
public:
    ActionJumpToCamera(void* reader, void* actor);
    virtual ~ActionJumpToCamera();
    virtual void Update(float dt, float tLocal);
    std::wstring name;
    unsigned char f44;
    bool f45;
    unsigned char f46;
    char pad47[9];
    float f50;
    float f54;
    float f58;
    float f5c;
    float f60;
    float f64;
    float f68;
    float f6c;
    float f70;
};

// FUNCTION: 0x007DC450
EC::Cutscene::Actor::ActionJumpToCamera::ActionJumpToCamera(void* reader, void* actor)
    : EC::Cutscene::Actor::Action((Gff4::ActionStructReader*)reader, (EC::Cutscene::Actor*)actor)
{
    f50 = 0.0f;
    f54 = 0.0f;
    f58 = 0.0f;
    f60 = 0.0f;
    f64 = 0.0f;
    f68 = 0.0f;
    f6c = 1.0f;
    actor = &DAT_00adef14;
    Gff4::StructReader* r = (Gff4::StructReader*)reader;
    Tmp buf;
    void* fld = ((Gff4::TemplateView*)r->GetTemplateView(buf.d))->FindFieldById(1);
    wchar_t* s = (wchar_t*)r->ReadStringPtr(fld, &actor);
    ((ECBase::ECString*)&name)->Assign(s);
    *(unsigned char*)&actor = 0;
    fld = ((Gff4::TemplateView*)r->GetTemplateView(buf.d))->FindFieldById(0x15c2);
    unsigned char b = r->ReadByte(fld, (unsigned char*)&actor);
    f44 = b != 0;
    *(unsigned char*)&actor = 0;
    fld = ((Gff4::TemplateView*)r->GetTemplateView(buf.d))->FindFieldById(0x15c3);
    b = r->ReadByte(fld, (unsigned char*)&actor);
    f45 = b != 0;
    f70 = 60.0f;
    f46 = 0;

}
