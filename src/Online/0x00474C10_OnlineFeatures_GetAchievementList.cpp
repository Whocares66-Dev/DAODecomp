class OnlineFeatures {
public:
    char pad0[0x6f00];
    int unk6F00;
    int* GetAchievementList();
};
// FUNCTION: 0x00474C10
int* OnlineFeatures::GetAchievementList()
{
    return &unk6F00;
}
