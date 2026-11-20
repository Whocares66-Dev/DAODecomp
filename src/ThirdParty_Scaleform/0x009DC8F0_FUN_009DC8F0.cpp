class ScaleformObject {
public:
    char pad[0x2a]; short state;
    void FUN_0095E830(int value);
    int FUN_009DC8F0(int value);
};
// FUNCTION: 0x009DC8F0
int ScaleformObject::FUN_009DC8F0(int value) {
    if (state == 0) FUN_0095E830(value);
    if (!(state > 0)) return 0;
    return state;
}
