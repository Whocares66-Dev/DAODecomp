class AnimModelLods {
public:
    char pad0[0];
};

class AnimBase {
public:
    unsigned int UnavailableLevels();
    void ReloadModel(int arg);
    bool LodLevelFromBand(int param_1, int param_2);
    int pad0[6];
    AnimModelLods* modelLods;
    int pad1[(0x150 - 0x1C) / 4];
    int ownerLodLevel;
};

class LodManager {
public:
    static char* LevelOrderRow(int row);
};

// FUNCTION: 0x00A5D5D0
bool AnimBase::LodLevelFromBand(int param_1, int param_2)
{
    bool changed = false;
    unsigned int unavail = UnavailableLevels();
    int* row = (int*)LodManager::LevelOrderRow(param_1);
    int& level = param_1;
    int i = 0;
    do {
        int lv = row[i];
        if ((unavail & (1 << lv)) == 0) {
            level = lv;
            break;
        }
        ++i;
    } while (i < 4);
    if (level != ownerLodLevel) {
        ownerLodLevel = level;
        ((AnimBase*)modelLods)->ReloadModel(param_2);
        changed = true;
    }
    return changed;
}


