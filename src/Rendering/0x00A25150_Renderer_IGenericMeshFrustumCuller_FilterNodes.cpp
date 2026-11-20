namespace std {
template<class T> class vector {
public:
    int _Myproxy;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    void push_back(const T& v);
};
}

namespace Renderer {
class ICuller {
public:
    virtual void SetCamera() = 0;
    virtual void vf04() = 0;
    virtual ~ICuller();
    virtual void FilterNodes(std::vector<unsigned int>* inputList, std::vector<unsigned int>* outputList) = 0;
    virtual void FilterObjects() = 0;
    virtual bool TestNode(unsigned int node) = 0;
    virtual void TestObject() = 0;
    virtual void TestSphere() = 0;
    int pad04[(0x20 - 4) / 4];
};

class IGenericMeshFrustumCuller : public ICuller {
public:
    virtual void SetCamera();
    virtual void vf04();
    virtual ~IGenericMeshFrustumCuller();
    virtual void FilterNodes(std::vector<unsigned int>* inputList, std::vector<unsigned int>* outputList);
    virtual void FilterObjects();
    virtual bool TestNode(unsigned int node);
    virtual void TestObject();
    virtual void TestSphere();
    int pad1[(0x290 - 0x20) / 4];
};
}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x00A25150
void Renderer::IGenericMeshFrustumCuller::FilterNodes(std::vector<unsigned int>* inputList, std::vector<unsigned int>* outputList)
{
    unsigned int* first = inputList->_Myfirst;
    if (first != 0) {
        int n = inputList->_Mylast - first;
        if ((unsigned)n > 0) {
            unsigned int* p;
            if (n != 0) {
                if (first > inputList->_Mylast)
                    _invalid_parameter_noinfo();
                if (first >= inputList->_Mylast)
                    _invalid_parameter_noinfo();
                p = first;
            } else {
                p = 0;
            }
            for (int i = 0; i < n; ++i, ++p) {
                if (TestNode(*p))
                    outputList->push_back(*p);
            }
        }
    }
}
