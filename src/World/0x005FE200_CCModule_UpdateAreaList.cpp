class ObjectTimer {
public:
    void Update();
};

class CSAreaList {
public:
    int UpdateStep();
};

class CCModule {
public:
    char pad0[0x2CC];
    CSAreaList* areaList;
    char pad1[0x488 - 0x2D0];
    ObjectTimer* timer;
    void UpdateAreaList();
};

// FUNCTION: 0x005FE200
void CCModule::UpdateAreaList()
{
    if (areaList != 0) {
        if (areaList->UpdateStep() == 0) {
            timer->Update();
            return;
        }
    }
}
