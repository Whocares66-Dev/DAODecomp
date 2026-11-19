namespace SmartData {
class Attribute {
public:
    int Get();
};
}

namespace std {
template<class T>
struct list {
    void push_back(const T& v);
};
}

class ClientAIMaster {
public:
    std::list<int> objectList;
    int AddObject(void* object);
};

// FUNCTION: 0x00649BE0
int ClientAIMaster::AddObject(void* object)
{
    int n = 0;
    if (object != 0) {
        SmartData::Attribute* attr = (SmartData::Attribute*)((char*)object + 4);
        if (attr->Get() == -1) {
        } else {
            int id = attr->Get();
            objectList.push_back(id);
            n = n + 1;
        }
    }
    return n;
}
