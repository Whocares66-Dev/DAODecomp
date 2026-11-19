class Stage {
public:
    void *data;
    unsigned size;

    bool GetBounds(float *stagePosition, void *stageOrientation, float *outMin, float *outMax);
};

class CutscenePlayer {
public:
    char pad0[0xa0];
    int stagePosition[4];
    int stageOrientation[4];
    int pad1;
    Stage stage;

    bool GetStageBounds(void *outMin, void *outMax);
};

// FUNCTION: 0x007D2CA0
bool CutscenePlayer::GetStageBounds(void *outMin, void *outMax)
{
    Stage *s = &stage;
    if (s->data != 0 && s->size > 0x1c && *(int *)s->data == 0x20464647 &&
        ((int *)s->data)[1] == 0x302e3456) {
        return s->GetBounds((float *)stagePosition, stageOrientation, (float *)outMin, (float *)outMax);
    }
    return false;
}
