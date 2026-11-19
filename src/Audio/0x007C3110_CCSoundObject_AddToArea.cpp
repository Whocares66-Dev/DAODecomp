// Candidate for 0x007C3110 CCSoundObject::AddToArea.

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

namespace Core {
template<class T>
class Vector {
public:
    int VectorIndexOf(T* value);
};
}

namespace std {
template<class T>
struct vector {
    void push_back(const T& v);
};
}

class CCObject {
public:
    void SetLocation(void* area, void* pos, int flag);
};

class CCSoundObject : public CCObject {
public:
    void SetAddToAreaFlag(bool flag);
    char pad0[0x4A4];
    unsigned char field_0x4a4;
    void AddToArea(void* area);
};

// FUNCTION: 0x007C3110
void CCSoundObject::AddToArea(void* area)
{
    CCObject::SetLocation(area, &pad0[0x120], 0);
    unsigned int id = ((SmartData::Attribute*)((char*)this + 4))->Get();
    char* list = (char*)area + 0x404;
    if (((Core::Vector<unsigned int>*)list)->VectorIndexOf(&id) == -1) {
        ((std::vector<unsigned int>*)list)->push_back(id);
    }
    if (field_0x4a4 != 0) {
        SetAddToAreaFlag(true);
    }
}
