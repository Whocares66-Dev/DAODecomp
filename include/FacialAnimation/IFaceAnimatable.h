#pragma once

namespace FacialAnimation
{
class FacialAnimationPlayer;
class FacialAnimationBlueprint;
// GraphicsStructures::Object's fifth base (+0x10, vftable 0x00AF83E4); the slot
// names are Object's overrides'.
class IFaceAnimatable
{
  public:
    virtual ~IFaceAnimatable()
    {
    }
    virtual FacialAnimationBlueprint *GetFaceFXActor() = 0;                            // slot 1 (Object 0x00543DC0)
    virtual FacialAnimationPlayer *GetFacialAnimationPlayer() = 0; // slot 2 (Object 0x0054F840: Object +0x1C0)
    virtual bool SetFacialAnimationPlayer(
        FacialAnimationPlayer *player) = 0; // slot 3 (Object 0x0054BCC0;
                                            // FacialAnimationPlayer::SetAnimatable tests the byte)
    virtual bool MarkDirtyIfShown() = 0;    // slot 4 (Object 0x00542980;
                                            // FacialAnimationPlayer::Update tests the byte)
};
} // namespace FacialAnimation
