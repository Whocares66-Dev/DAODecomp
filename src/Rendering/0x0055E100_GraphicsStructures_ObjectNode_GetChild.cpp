extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace GraphicsStructures { class ObjectNode; }
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* m_first;
    T* m_last;
    T* m_end;
    static T s_default;
    __forceinline unsigned int size() const { return m_first == 0 ? 0 : (unsigned int)(m_last - m_first); }
    __forceinline T& at(unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(m_first + i);
    }
    __forceinline T& operator[](unsigned int i) {
        if (i < size()) return at(i);
        return s_default;
    }
};
}
namespace GraphicsStructures {
class ObjectNode {
public:
    char pad0[0x10];
    ECBase::ECDynArray<ObjectNode*> children;
    void* GetChild(unsigned int index);
};
}
// FUNCTION: 0x0055E100
void* GraphicsStructures::ObjectNode::GetChild(unsigned int index)
{
    return children[index];
}
