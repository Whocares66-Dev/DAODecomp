namespace std {
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned int size() const { return first == 0 ? 0 : last - first; }
    __forceinline unsigned int capacity() const { return first == 0 ? 0 : end - first; }
    void push_back(const T& v);
    void* insert(void* result, void* container, void* where, const T* value);
};
}

namespace Pathfinding {
struct Node {
    unsigned int f0;
    unsigned int f4;
    unsigned int f8;
    unsigned int fC;
    unsigned int w10;
};

struct Quad {
    unsigned int f0;
    unsigned int f4;
    unsigned int f8;
    unsigned int fC;
};

class AStarSearch {
public:
    char pad0[0x10];
    int NodeState(Node* out);
    void BuildPath(void* goalNode, std::vector<void*>* outKeys);
};
}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x00A52570
void Pathfinding::AStarSearch::BuildPath(void* goalNode, std::vector<void*>* outKeys)
{
    Quad out;
    Node* pvVar1 = (Node*)(void* volatile&)goalNode;
    std::vector<void*>* keys = outKeys;
    goalNode = (void*)pvVar1->f8;
    keys->push_back(goalNode);
    out.fC = pvVar1->fC;
    if (out.fC != (unsigned int)-1) {
        do {
            out.f8 = out.fC;
            if (this->NodeState((Node*)&out) != 1) {
                break;
            }
            goalNode = (void*)out.f8;
            if (outKeys->size() < outKeys->capacity()) {
                void** p = outKeys->last;
                *p = goalNode;
                outKeys->last = p + 1;
            } else {
                void** where = outKeys->last;
                if (outKeys->first > where) {
                    _invalid_parameter_noinfo();
                }
                int result[2];
                outKeys->insert(result, outKeys, where, &goalNode);
            }
        } while (out.fC != (unsigned int)-1);
    }
}
