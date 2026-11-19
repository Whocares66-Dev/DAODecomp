namespace std {
template<class T> struct vector {
    vector() throw();
    vector(const vector& other) throw();
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class SharedCharacterStage {
public:
    char pad0[0x6ec];
    std::vector<unsigned int> objects;
    std::vector<unsigned int> GetObjectList();
};

// FUNCTION: 0x0076AE60
std::vector<unsigned int> SharedCharacterStage::GetObjectList()
{
    return objects;
}
