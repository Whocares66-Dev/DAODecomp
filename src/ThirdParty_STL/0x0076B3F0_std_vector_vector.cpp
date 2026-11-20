struct Guard { Guard() {} ~Guard(); };
namespace GameModePartyPicker { struct StageEntry { int d[13]; }; }
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    Guard guard;
    vector(unsigned int count);
    void resize(unsigned int count);
};
}
// FUNCTION: 0x0076B3F0 std::vector<GameModePartyPicker::StageEntry>::vector
std::vector<GameModePartyPicker::StageEntry>::vector(unsigned int count)
    : first(0), last(0), end(0)
{
    if (count > 0) resize(count);
}

