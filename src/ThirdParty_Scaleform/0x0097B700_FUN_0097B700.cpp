#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxLogBase.h"  // verified class header (tools/adopt.py)
// The renderer header carries a separate reference-count base declaration.
namespace Rendering {
#include "GRenderer.h"  // verified class header (tools/adopt.py)
}

// Color-transform storage is independent of the renderer interface.
class Cxform { public: Cxform() throw(); int pad[8]; };
class GMatrix2D { public: void SetIdentity(); int pad[8]; };
class GFxCharacter : public GRefCountBaseImpl, public GFxLogBase<GFxCharacter> {
public:
    volatile int unk14; int unk18; int unk1C; volatile float unk20; int* volatile unk24;
    int cxform[8]; GMatrix2D matrix; unsigned short unk68; unsigned char unk6A;
    virtual bool vf04();
    GFxCharacter(int* p, int constants) throw();
};
// Initializes a character's state and transformation.
// FUNCTION: 0x0097B700
GFxCharacter::GFxCharacter(int* p, int constants) throw() { unk14 = constants; unk20 = 0.0f; unk24 = p; unk18 = -1; ((Cxform*)cxform)->Cxform::Cxform(); matrix.SetIdentity(); unk68 = 0; unk6A = 0; }






