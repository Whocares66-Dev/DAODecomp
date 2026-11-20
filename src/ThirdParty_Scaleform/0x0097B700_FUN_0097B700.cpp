class GRefCountBaseImpl { public: GRefCountBaseImpl() throw(); virtual ~GRefCountBaseImpl() throw() {} int pad[3]; };
template<class T> class GFxLogBase { public: virtual ~GFxLogBase() throw() {} };
class GRenderer { public: class Cxform { public: Cxform() throw(); int pad[8]; }; };
class GMatrix2D { public: void SetIdentity(); int pad[8]; };
class GFxCharacter : public GRefCountBaseImpl, public GFxLogBase<GFxCharacter> {
public:
    volatile int unk14; int unk18; int unk1C; volatile float unk20; int* volatile unk24;
    int cxform[8]; GMatrix2D matrix; unsigned short unk68; unsigned char unk6A;
    GFxCharacter(int* p, int constants) throw();
};
// Initializes a character's state and transformation.
// FUNCTION: 0x0097B700
GFxCharacter::GFxCharacter(int* p, int constants) throw() { unk14 = constants; unk20 = 0.0f; unk24 = p; unk18 = -1; ((GRenderer::Cxform*)cxform)->GRenderer::Cxform::Cxform(); matrix.SetIdentity(); unk68 = 0; unk6A = 0; }






