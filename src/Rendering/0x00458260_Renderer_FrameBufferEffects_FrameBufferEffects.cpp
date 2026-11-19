// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4: 0 bytes differ in the function; all 77 bytes and every call site match. Remaining issue is a reference/name one: the member std::vector<void*> destructor (our compiler-generated ~vector, stand-in `~vector() { _Tidy(); }`) sits at 0x46C760, which the library names std::vector<void*>::_Tidy; the 5-byte mismatch is in that compiler-generated callee, not this function. Tried: ~vector with throw() (same score); dropping ~vector and calling effects._Tidy() explicitly (loses EH frame, 16 bytes). Suspect the original's 0x46C760 is a folded/ICF'd _Tidy body, so a NAME-level mismatch: the library name _Tidy may be right for the call but our ~vector body differs. Possible NAME: 0x0046C760 library name may be right for _Tidy but the vector's dtor shape is unresolved.
namespace std {
template<class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Renderer {

class FrameBufferEffects {
public:
    std::vector<void*> effects;
    unsigned char enabled;

    void DeleteAll();
    ~FrameBufferEffects();
};

// FUNCTION: 0x00458260
FrameBufferEffects::~FrameBufferEffects()
{
    DeleteAll();
}

}
