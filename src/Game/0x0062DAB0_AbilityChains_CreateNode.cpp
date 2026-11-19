namespace std {
template<class T> class vector {
public:
    vector(int);
    ~vector();
    void push_back(T const& v);
    int pad[4];
};
}

class AbilityNode {
public:
    AbilityNode(AbilityNode* const& p) : children(0), parent(p) {}
    std::vector<AbilityNode*> children;
    AbilityNode* parent;
};

class AbilityChains {
public:
    AbilityNode* CreateNode(AbilityNode* parent);
};

// FUNCTION: 0x0062DAB0
AbilityNode* AbilityChains::CreateNode(AbilityNode* parent)
{
    AbilityNode* result = new AbilityNode(parent);
    parent = result;
    if (result != 0) {
        ((std::vector<AbilityNode*>*)this)->push_back(parent);
    }
    return result;
}
