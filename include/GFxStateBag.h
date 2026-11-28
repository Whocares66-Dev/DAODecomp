#pragma once
// GFxStateBag: Scaleform's bag of shared states (render config, log, file
// opener ...), an interface with virtual functions that GFxMovieRoot carries as
// an embedded part at +0x10 (the matched code reads `stateBag` there). No RTTI
// of its own and no constructor in the exe, so the vftable's length is not
// proven: the code reaching it calls slot 3 (`call [vftable+0xC]` with the
// state type, 0x00510EE3), so slots 0..2 are declared by slot number only and
// nothing past slot 3 is claimed. GetRenderConfig (0x00510EE0, `ret 4`, hidden
// result pointer in the argument): stores GetState(1), the render-config state,
// in *out and returns out.
class GFxState;
class GFxRenderConfig;

class GFxStateBag
{
  public:
    virtual void vf00();                  // slot 0
    virtual void vf04();                  // slot 1
    virtual void vf08();                  // slot 2
    virtual GFxState *GetState(int type); // slot 3, called by GetRenderConfig with type 1

    GFxRenderConfig **GetRenderConfig(GFxRenderConfig **out); // 0x00510EE0
};
