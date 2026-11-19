namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
    static void Format(void* dest, unsigned short* format, ...);
    int pad[7];
};
}

namespace EC {
namespace Cutscene {
class Actor {
public:
    void UpdatePoseTransition();
    void* FindConversationParticipant();

    char pad0[0x454];
    int pose;
    int previousPose;
    char pad1[0x494 - 0x45C];
    ECBase::ECString previousPoseClip;
    ECBase::ECString transitionClip;
    float poseTimeIn;
    float transitionLength;
    char pad3[4];
    float transitionDelay;
    char pad4[0x4DF - 0x4DC];
    bool followerRuleApplied;
    char pad5[0x4EC - 0x4E0];
    int ambientAnimPattern;
};
}
}

// FUNCTION: 0x007CE490
void EC::Cutscene::Actor::UpdatePoseTransition()
{
    transitionClip.Assign(L"");
    void* p = FindConversationParticipant();
    if (p != 0) {
        int* q = (int*)p;
        if (q[2] != -1) {
            previousPose = q[2];
        }
        q[2] = pose;
        poseTimeIn = *(float*)((char*)p + 0xc);
        q[4] = ambientAnimPattern;
    }
    if (!followerRuleApplied) {
        transitionLength = 0.0f;
        int iVar1 = previousPose;
        if (iVar1 == -1) {
            transitionDelay = 0.0f;
        }
        if (pose == iVar1 || iVar1 == -1) {
            transitionDelay = 0.0f;
        } else {
            ECBase::ECString::Format(&previousPoseClip, (unsigned short*)L"pose_%d", iVar1);
            ECBase::ECString::Format(&transitionClip, (unsigned short*)L"transition_%d_%d", previousPose, pose);
            if (p != 0) {
                *(float*)((char*)p + 0xc) = 0.0f;
                return;
            }
        }
    }
}
