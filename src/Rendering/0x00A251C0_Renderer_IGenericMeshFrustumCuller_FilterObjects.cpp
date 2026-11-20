namespace std {
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    void push_back(const T& v);
};
}

class IObjectStandIn;

void _invalid_parameter_noinfo();

namespace Renderer {
class ICuller {
public:
    virtual void SetCamera() = 0;
    virtual void vf04() = 0;
    virtual ~ICuller();
    virtual void FilterNodes() = 0;
    virtual void FilterObjects(std::vector<unsigned int>* inputList, std::vector<unsigned int>* outputList) = 0;
    virtual void TestNode() = 0;
    virtual bool TestObject(IObjectStandIn* object) = 0;
    virtual bool TestSphere(void* center, float radius) = 0;
};

class IGenericMeshFrustumCuller : public ICuller {
public:
    virtual void SetCamera();
    virtual void vf04();
    virtual ~IGenericMeshFrustumCuller();
    virtual void FilterNodes();
    virtual void FilterObjects(std::vector<unsigned int>* inputList, std::vector<unsigned int>* outputList);
    virtual void TestNode();
    virtual bool TestObject(IObjectStandIn* object);
    virtual bool TestSphere(void* center, float radius);
};
}

// FUNCTION: 0x00A251C0
void Renderer::IGenericMeshFrustumCuller::FilterObjects(std::vector<unsigned int>* inputList, std::vector<unsigned int>* outputList)
{
    std::vector<unsigned int>* in = inputList;
    unsigned int* p = in->first;
    unsigned int count;
    if (p == 0)
        count = 0;
    else
        count = ((int)in->last - (int)p) >> 2;
    if (p != 0) {
        if ((unsigned)(in->last - p) > 0) {
            if (p > in->last)
                _invalid_parameter_noinfo();
            if (p >= in->last)
                _invalid_parameter_noinfo();
        } else {
            p = 0;
        }
    } else {
        p = 0;
    }
    for (; count > 0; --count) {
        if (TestObject((IObjectStandIn*)*p))
            outputList->push_back(*p);
        ++p;
    }
}
