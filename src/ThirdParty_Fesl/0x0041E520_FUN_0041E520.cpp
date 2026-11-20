namespace DirtySDK { void TelemApiUpdate(int value); }
class FUN_0041E520 {
public:
    void Run(int unused);
    int pad0[2];
    int value;
};
// FUNCTION: 0x0041E520
void FUN_0041E520::Run(int unused)
{
    DirtySDK::TelemApiUpdate(this->value);
}
