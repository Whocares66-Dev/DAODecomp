extern "C" void __cdecl _invalid_parameter_noinfo();

class AbilityTreeNode;

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* begin;
    T* end;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    T& At(unsigned int index) {
        if (index < size()) {
            return (*this)[index];
        }
        return s_default;
    }
    static T s_default;
};
}

class AbilityTreeNode {
public:
    int pad0;
    ECBase::ECDynArray<AbilityTreeNode*> kids;   // +4
    void DestroyChildren();
    void FreeChildren(char keepBuffer);
};

// FUNCTION: 0x0062D000
void AbilityTreeNode::DestroyChildren()
{
    int count = kids.size();
    for (int i = 0; i < count; ++i) {
        kids.At(i)->DestroyChildren();
    }
    FreeChildren(0);
}
