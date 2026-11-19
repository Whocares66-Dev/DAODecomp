// Candidate for 0x0069A920 CCObject::AppendModelObjects.

namespace std {
template <class T>
class vector {
public:
    void push_back(const T& value);
};
}

class CCObject {
public:
    unsigned int GetModelObject();
    void AppendModelObjects(std::vector<unsigned int>* outVector);
};

// FUNCTION: 0x0069A920
void CCObject::AppendModelObjects(std::vector<unsigned int>* outVector)
{
    if (GetModelObject())
    {
        unsigned int id = GetModelObject();
        outVector->push_back(id);
    }
}
