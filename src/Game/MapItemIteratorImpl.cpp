#include "../../include/MapItemIteratorImpl.h"

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

// From src/Game/0x007642F0_MapItemIteratorImpl_MapItemIteratorImpl.cpp
// FUNCTION: 0x007642F0
MapItemIteratorImpl::MapItemIteratorImpl(void* pmap)
    : map((std::map<unsigned int, CCItem*>*)pmap), validVolatile(false)
{
    std::map<unsigned int, CCItem*>* m = *(std::map<unsigned int, CCItem*>* volatile*)&map;
    if (m->empty()) {
        validVolatile = false;
        return;
    }
    it = m->begin();
    validVolatile = true;
}

// From src/Game/0x00764330_MapItemIteratorImpl_Next.cpp
// FUNCTION: 0x00764330
void MapItemIteratorImpl::Next() {
    std::_Tree<Elem>::const_iterator* p = (std::_Tree<Elem>::const_iterator*)&it;
    MapItemTreeOwner* m = (MapItemTreeOwner*)map;
    if (p->valid != 0) {
        p->_Inc();
        MapItemNode* h = m->head;
        if (p->owner == 0 || p->owner != m) {
            _invalid_parameter_noinfo();
        }
        if (p->node == h) {
            p->valid = 0;
        }
    }
}

// From src/Game/0x00764370_MapItemIteratorImpl_Previous.cpp
// FUNCTION: 0x00764370
void MapItemIteratorImpl::Previous() {
    std::_Tree<Elem>::const_iterator* iter = (std::_Tree<Elem>::const_iterator*)&it;
    MapItemMap* m = (MapItemMap*)map;
    if (iter->valid != 0) {
        int* first = m->head->first;
        if (iter->owner == 0 || iter->owner != (MapItemTreeOwner*)m) {
            _invalid_parameter_noinfo();
        }
        if ((int*)iter->node == first) {
            iter->valid = 0;
        } else {
            ((std::_Tree_const_iterator<int>*)iter)->_Dec();
        }
    }
}

// From src/Game/0x007643B0_MapItemIteratorImpl_Current.cpp
// FUNCTION: 0x007643B0
CCItem* MapItemIteratorImpl::Current() {
    MapItemMap* m = (MapItemMap*)map;
    int* p;
    if (valid != 0) {
        p = it.Ptr();
    } else {
        p = (int*)((char*)m + 0x10);
    }
    return (CCItem*)*p;
}

// From src/Game/0x007643F0_MapItemIteratorImpl_CurrentId.cpp
// FUNCTION: 0x007643F0
int MapItemIteratorImpl::CurrentId() {
    MapItemMap* m = (MapItemMap*)map;
    int* p;
    if (valid != 0) {
        if (it.owner == 0) {
            _invalid_parameter_noinfo();
        }
        if (it.node == it.owner->head) {
            _invalid_parameter_noinfo();
        }
        p = &it.node->value;
    } else {
        p = (int*)((char*)m + 0x10);
    }
    return ((SmartData::Attribute*)(*p + 4))->Get();
}

// From src/Game/0x00764440_MapItemIteratorImpl_Key.cpp
// FUNCTION: 0x00764440
int MapItemIteratorImpl::Key() {
    int* m = (int*)map;
    if (valid) {
        KV* p = it.arrow();
        int r = p->first;
        __assume(p != 0);
        return r;
    }
    return m[3];
}
