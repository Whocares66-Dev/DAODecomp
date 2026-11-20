class GFxLoaderTask {
public:
    void FUN_0091D370(void* process, int value);
};
class GFxLoadProcess {
public:
    int pad00[9];
    int unk24;
    GFxLoaderTask* unk28;
    void vfunction2_for_GFxLoaderTask();
};
// FUNCTION: 0x0091F000
void GFxLoadProcess::vfunction2_for_GFxLoaderTask() {
    unk28->FUN_0091D370(this, unk24);
}
