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
    bool flag;
    unsigned int key;
};

class GroupedInputs {
public:
    int pad0[0x3c];
    std::vector<Mapping> firstKeyMappings;
    std::vector<Mapping> secondKeyMappings;
    void AddMapperEntries(const unsigned int* first, const unsigned int* second);
};
}
}

// FUNCTION: 0x00894490
void Eclipse::GroupedInputMappings::GroupedInputs::AddMapperEntries(const unsigned int* first, const unsigned int* second)
{
    Mapping m;
    m.key = *first;
    m.flag = true;
    this->firstKeyMappings.push_back(m);
    m.key = *second;
    m.flag = true;
    this->secondKeyMappings.push_back(m);
}
