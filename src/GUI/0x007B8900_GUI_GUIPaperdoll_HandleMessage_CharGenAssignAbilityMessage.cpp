namespace std {
template<class T> struct vector {
    void push_back(const T& v);
};
}

namespace Core {
template<class T> struct VectorOps {
    void VectorRemoveValue(const T& value);
    bool VectorContains(T* value);
};
}

namespace GUI {
// keeps its own GUIPaperdoll: C2065 'field_0xF0' : undeclared identifier
class GUIPaperdoll {
public:
    char pad0[0xF0];
    std::vector<unsigned int> field_0xF0;
    bool HandleMessage_CharGenAssignAbilityMessage(void* param_1);
};
}

// FUNCTION: 0x007B8900
bool GUI::GUIPaperdoll::HandleMessage_CharGenAssignAbilityMessage(void* param_1)
{
    unsigned int* value = (unsigned int*)((char*)param_1 + 8);
    if ((int)*value < 0) {
        param_1 = (void*)(-(int)*value);
        ((Core::VectorOps<void*>*)&field_0xF0)->VectorRemoveValue(param_1);
        return true;
    }
    if (!((Core::VectorOps<unsigned int>*)&field_0xF0)->VectorContains(value)) {
        field_0xF0.push_back(*value);
    }
    return true;
}
