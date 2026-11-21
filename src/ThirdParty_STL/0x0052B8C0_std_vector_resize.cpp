#include <vector>
struct GuiMovieEntry {
    int data[5];
    ~GuiMovieEntry();
    bool operator==(const GuiMovieEntry& rhs) const { return data[0] == rhs.data[0]; }
    bool operator<(const GuiMovieEntry& rhs) const { return data[0] < rhs.data[0]; }
};
// FUNCTION: 0x0052B8C0 std::vector<GuiMovieEntry>::resize
template class std::vector<GuiMovieEntry>;
