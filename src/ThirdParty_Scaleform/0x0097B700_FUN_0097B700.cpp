#include "GRefCountBase.h"
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxLogBase.h"  // verified class header (tools/adopt.py)
#include "GRenderer.h"  // verified class header (tools/adopt.py)
#include "gfx/GMatrix2D.h"

class GFxCharacter : public GRefCountBaseImpl, public GFxLogBase<GFxCharacter> {
public:
    volatile int unk14; int unk18; int unk1C; volatile float unk20; int* volatile unk24;
    char cxform[sizeof(GRenderer::Cxform)]; char matrix[0x20]; unsigned short unk68; unsigned char unk6A;
    virtual bool IsVerboseActionErrors() const;
    GFxCharacter(int* p, int constants) throw();
};
// Initializes a character's state and transformation.
// FUNCTION: 0x0097B700
GFxCharacter::GFxCharacter(int* p, int constants) throw() { unk14 = constants; unk20 = 0.0f; unk24 = p; unk18 = -1; ((GRenderer::Cxform*)cxform)->GRenderer::Cxform::Cxform(); ((GMatrix2D*)matrix)->SetIdentity(); unk68 = 0; unk6A = 0; }






