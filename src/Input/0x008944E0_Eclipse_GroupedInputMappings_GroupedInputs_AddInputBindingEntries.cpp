namespace std {
template <class T>
struct vector {
    int unk[4];
    void push_back(const T& value);
};
}

namespace Eclipse {
namespace GroupedInputMappings {
struct Mapping {
    unsigned char flag;
    int index;
};

class GroupedInputs {
public:
    int pad0[0x3c];
    std::vector<Mapping> firstKeyMappings;
    std::vector<Mapping> secondKeyMappings;
    void AddInputBindingEntries(int* index0, int* index1);
};
}
}

// FUNCTION: 0x008944E0
void Eclipse::GroupedInputMappings::GroupedInputs::AddInputBindingEntries(int* index0, int* index1)
{
    Mapping m;
    m.index = *index0;
    m.flag = 0;
    this->firstKeyMappings.push_back(m);
    m.index = *index1;
    m.flag = 0;
    this->secondKeyMappings.push_back(m);
}
