namespace SmartData {
class Attribute {
public:
    int pad0[4];
    Attribute(const int& value);
    ~Attribute();
};
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int IndexOf(const void* value);
};
}

namespace std {
template<class T>
class vector {
public:
    void push_back(const T& value);
};
}

class RecipeTable {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void Refresh();
    void* GetAddress_0xC();
};

class Inventory {
public:
    char pad0[0x38];
    RecipeTable recipes;
    void LearnRecipe(int recipe);
};

// FUNCTION: 0x007408B0
void Inventory::LearnRecipe(int recipe)
{
    {
        SmartData::Attribute attr(recipe);
        ECBase::ECDynArray<SmartData::Attribute>* list =
            (ECBase::ECDynArray<SmartData::Attribute>*)recipes.GetAddress_0xC();
        if (list->IndexOf(&attr) == -1) {
            ((std::vector<SmartData::Attribute>*)list)->push_back(attr);
        }
    }
    recipes.Refresh();
}
