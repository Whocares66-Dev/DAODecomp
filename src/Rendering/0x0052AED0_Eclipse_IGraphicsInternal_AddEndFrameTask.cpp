namespace std {
template<class T>
struct vector {
    void push_back(const T& value);
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    int unk0[71];                          // +0x000 .. +0x11B
    std::vector<unsigned int> unk11C;      // +0x11C
    void AddEndFrameTask(unsigned int task);
};
}

// FUNCTION: 0x0052AED0
void Eclipse::IGraphicsInternal::AddEndFrameTask(unsigned int task)
{
    unk11C.push_back(task);
}
