#include <vector>
class CCModule {
public:
    struct TagIndexEntry { int unk0[34]; };
    template<class T> void InsertVectorElementAt(const T& val, unsigned index);
};
// FUNCTION: 0x00601B10
template<class T> void CCModule::InsertVectorElementAt(const T& val, unsigned index)
{
    std::vector<T>* v = reinterpret_cast<std::vector<T>*>(this);
    if (index < v->size())
        v->insert(v->begin() + index, val);
    else
        v->push_back(val);
}
template void CCModule::InsertVectorElementAt<CCModule::TagIndexEntry>(const CCModule::TagIndexEntry&, unsigned);
