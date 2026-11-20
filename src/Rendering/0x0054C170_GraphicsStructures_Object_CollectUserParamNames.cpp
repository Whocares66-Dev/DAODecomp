extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wchar_t buf[8];
    int pad0[1];
    unsigned int mysize;
    int pad1[1];
};
template<class T>
class vector {
public:
    void push_back(const T& value);
};
}

class Core {
public:
    template<class T> int VectorIndexOf(const T& name);
};

namespace Graphics {
class IRenderableNode {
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
    virtual void vf2C();
    virtual void vf30();
    virtual void GetUserParamName(std::wstring* out);
};
}

namespace PtrVector_AtOrDefault {
extern Graphics::IRenderableNode* s_default;
}

struct NodeVec {
    Graphics::IRenderableNode** first;
    Graphics::IRenderableNode** last;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(((int)last - (int)first) >> 2); }
    __forceinline Graphics::IRenderableNode*& operator[](unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(first + pos);
    }
    __forceinline Graphics::IRenderableNode** AtOrDefault(unsigned int index) {
        if (index < size())
            return &(*this)[index];
        return &PtrVector_AtOrDefault::s_default;
    }
};

namespace GraphicsStructures {
class Object {
public:
    void CollectUserParamNames(std::vector<std::wstring>* outNames);
private:
    int pad0[0x5c / 4];
    NodeVec nodes;
};
}

// FUNCTION: 0x0054C170
void GraphicsStructures::Object::CollectUserParamNames(std::vector<std::wstring>* outNames)
{
    unsigned int count = nodes.size();
    std::wstring name;
    unsigned int i = 0;
    if (count > 0) {
        do {
            Graphics::IRenderableNode* node = *nodes.AtOrDefault(i);
            node->GetUserParamName(&name);
            if (name.mysize > 0) {
                if (((Core*)outNames)->VectorIndexOf(name) == -1)
                    outNames->push_back(name);
            }
            ++i;
        } while (i < count);
    }
}
