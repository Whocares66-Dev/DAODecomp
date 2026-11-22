#include <windows.h>
void __cdecl _invalid_parameter_noinfo();
namespace GraphicsStructures {
struct NodeVec { unsigned f0, f4, f8; };
class PHYToXMLBuilder {
public:
    char pad0[8]; NodeVec nodes8;
    bool SetAttribute(void*, void*, void*);
    void SetShapeCollisionMask(unsigned mask);
};
}
// FUNCTION: 0x005AD630
void GraphicsStructures::PHYToXMLBuilder::SetShapeCollisionMask(unsigned mask)
{
    static const wchar_t* s_GROUP_MASK_ALL = L"GROUP_MASK_ALL";
    static const wchar_t* s_GROUP_MASK_ITEMS = L"GROUP_MASK_ITEMS";
    static const wchar_t* s_GROUP_MASK_CREATURES = L"GROUP_MASK_CREATURES";
    static const wchar_t* s_GROUP_MASK_PLACEABLES = L"GROUP_MASK_PLACEABLES";
    static const wchar_t* s_GROUP_MASK_TRIGGERS = L"GROUP_MASK_TRIGGERS";
    static const wchar_t* s_GROUP_MASK_STATICGEOMETRY = L"GROUP_MASK_STATICGEOMETRY";
    static const wchar_t* s_GROUP_MASK_NONWALKABLE = L"GROUP_MASK_NONWALKABLE";
    static const wchar_t* s_GROUP_MASK_WALKABLE = L"GROUP_MASK_WALKABLE";
    static const wchar_t* s_GROUP_MASK_WATER = L"GROUP_MASK_WATER";
    static const wchar_t* s_GROUP_MASK_TERRAIN_WALL = L"GROUP_MASK_TERRAIN_WALL";
    if (mask == 0xffffffff) {
        NodeVec* p = &nodes8;
        unsigned last = p->f8;
        if (p->f4 > last) _invalid_parameter_noinfo();
        NodeVec* v = p;
        struct { unsigned a; unsigned b; } volatile tmp;
        tmp.b = last;
        if (last <= p->f4) _invalid_parameter_noinfo();
        p = (NodeVec*)(last - 4);
        if (!((unsigned)p < v->f8)) _invalid_parameter_noinfo();
        SetAttribute(*(void**)p, (void*)s_GROUP_MASK_ALL, (void*)L"true");
    }
    if (mask & 1) {
        NodeVec* p = &nodes8;
        unsigned last = p->f8;
        if (p->f4 > last) _invalid_parameter_noinfo();
        NodeVec* v = p;
        struct { unsigned a; unsigned b; } volatile tmp;
        tmp.b = last;
        if (last <= p->f4) _invalid_parameter_noinfo();
        p = (NodeVec*)(last - 4);
        if (!((unsigned)p < v->f8)) _invalid_parameter_noinfo();
        SetAttribute(*(void**)p, (void*)s_GROUP_MASK_ITEMS, (void*)L"true");
    }
    if (mask & 2) {
        NodeVec* p = &nodes8;
        unsigned last = p->f8;
        if (p->f4 > last) _invalid_parameter_noinfo();
        NodeVec* v = p;
        struct { unsigned a; unsigned b; } volatile tmp;
        tmp.b = last;
        if (last <= p->f4) _invalid_parameter_noinfo();
        p = (NodeVec*)(last - 4);
        if (!((unsigned)p < v->f8)) _invalid_parameter_noinfo();
        SetAttribute(*(void**)p, (void*)s_GROUP_MASK_CREATURES, (void*)L"true");
    }
    if (mask & 4) {
        NodeVec* p = &nodes8;
        unsigned last = p->f8;
        if (p->f4 > last) _invalid_parameter_noinfo();
        NodeVec* v = p;
        struct { unsigned a; unsigned b; } volatile tmp;
        tmp.b = last;
        if (last <= p->f4) _invalid_parameter_noinfo();
        p = (NodeVec*)(last - 4);
        if (!((unsigned)p < v->f8)) _invalid_parameter_noinfo();
        SetAttribute(*(void**)p, (void*)s_GROUP_MASK_PLACEABLES, (void*)L"true");
    }
    if (mask & 8) {
        NodeVec* p = &nodes8;
        unsigned last = p->f8;
        if (p->f4 > last) _invalid_parameter_noinfo();
        NodeVec* v = p;
        struct { unsigned a; unsigned b; } volatile tmp;
        tmp.b = last;
        if (last <= p->f4) _invalid_parameter_noinfo();
        p = (NodeVec*)(last - 4);
        if (!((unsigned)p < v->f8)) _invalid_parameter_noinfo();
        SetAttribute(*(void**)p, (void*)s_GROUP_MASK_TRIGGERS, (void*)L"true");
    }
    if (mask & 0x20) {
        NodeVec* p = &nodes8;
        unsigned last = p->f8;
        if (p->f4 > last) _invalid_parameter_noinfo();
        NodeVec* v = p;
        struct { unsigned a; unsigned b; } volatile tmp;
        tmp.b = last;
        if (last <= p->f4) _invalid_parameter_noinfo();
        p = (NodeVec*)(last - 4);
        if (!((unsigned)p < v->f8)) _invalid_parameter_noinfo();
        SetAttribute(*(void**)p, (void*)s_GROUP_MASK_STATICGEOMETRY, (void*)L"true");
    }
    if (mask & 0x1000000) {
        NodeVec* p = &nodes8;
        unsigned last = p->f8;
        if (p->f4 > last) _invalid_parameter_noinfo();
        NodeVec* v = p;
        struct { unsigned a; unsigned b; } volatile tmp;
        tmp.b = last;
        if (last <= p->f4) _invalid_parameter_noinfo();
        p = (NodeVec*)(last - 4);
        if (!((unsigned)p < v->f8)) _invalid_parameter_noinfo();
        SetAttribute(*(void**)p, (void*)s_GROUP_MASK_NONWALKABLE, (void*)L"true");
    }
    if (mask & 0x2000000) {
        NodeVec* p = &nodes8;
        unsigned last = p->f8;
        if (p->f4 > last) _invalid_parameter_noinfo();
        NodeVec* v = p;
        struct { unsigned a; unsigned b; } volatile tmp;
        tmp.b = last;
        if (last <= p->f4) _invalid_parameter_noinfo();
        p = (NodeVec*)(last - 4);
        if (!((unsigned)p < v->f8)) _invalid_parameter_noinfo();
        SetAttribute(*(void**)p, (void*)s_GROUP_MASK_WALKABLE, (void*)L"true");
    }
    if (mask & 0x100) {
        NodeVec* p = &nodes8;
        unsigned last = p->f8;
        if (p->f4 > last) _invalid_parameter_noinfo();
        NodeVec* v = p;
        struct { unsigned a; unsigned b; } volatile tmp;
        tmp.b = last;
        if (last <= p->f4) _invalid_parameter_noinfo();
        p = (NodeVec*)(last - 4);
        if (!((unsigned)p < v->f8)) _invalid_parameter_noinfo();
        SetAttribute(*(void**)p, (void*)s_GROUP_MASK_WATER, (void*)L"true");
    }
    if (mask & 0x10000) {
        NodeVec* p = &nodes8;
        unsigned last = p->f8;
        if (p->f4 > last) _invalid_parameter_noinfo();
        NodeVec* v = p;
        struct { unsigned a; unsigned b; } volatile tmp;
        tmp.b = last;
        if (last <= p->f4) _invalid_parameter_noinfo();
        p = (NodeVec*)(last - 4);
        if (!((unsigned)p < v->f8)) _invalid_parameter_noinfo();
        SetAttribute(*(void**)p, (void*)s_GROUP_MASK_TERRAIN_WALL, (void*)L"true");
    }
}
