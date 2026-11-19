// Candidate for 0x0054B600 GraphicsStructures::Object::AppendEntryNames.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
private:
    int pad[7];
};
template<class T> class vector {
public:
    void push_back(const T& v);
};
}

namespace Animation {
class ModelAnimationTree {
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
    virtual void vf24();
    virtual void vf28();
    virtual const wchar_t* GetTreeName();
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int Count() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    T* first;
    T* last;
    int pad[2];
    static T s_default;
};
}

namespace GraphicsStructures {
class Object {
public:
    void AppendEntryNames(std::vector<std::wstring>* outNames);
private:
    int pad0[0x180 / 4];
    ECBase::ECDynArray<Animation::ModelAnimationTree*> animationTrees;
};
}

// FUNCTION: 0x0054B600
void GraphicsStructures::Object::AppendEntryNames(std::vector<std::wstring>* outNames)
{
    for (unsigned int i = 0; i < animationTrees.Count(); ++i) {
        Animation::ModelAnimationTree** p;
        if (i < animationTrees.Count())
            p = animationTrees.first + i;
        else
            p = &ECBase::ECDynArray<Animation::ModelAnimationTree*>::s_default;
        std::wstring name((*p)->GetTreeName());
        outNames->push_back(name);
    }
}
