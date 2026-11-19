class GdaTables {
public:
    static void* GetAnimName(int clipId, bool* found);
};

class AnimBase {
public:
    void* FindTreeNameForClip(void* clipName);
    void* GetClipRootTreeName(int clipId);
};

// FUNCTION: 0x00A5F440
void* AnimBase::GetClipRootTreeName(int clipId)
{
    void* result = 0;
    bool found = false;
    void* name = GdaTables::GetAnimName(clipId, &found);
    if (found) {
        result = FindTreeNameForClip(name);
    }
    return result;
}
