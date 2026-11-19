// Candidate for 0x007C4F50 AreaObjectsIterator::LessByScreenX. Check: python tools/daocheck.py <this file>

namespace World {
int __cdecl ObjectScreenX(void* object);
}

// FUNCTION: 0x007C4F50
bool __cdecl LessByScreenX(void* a, void* b)
{
    int left = World::ObjectScreenX(a);
    int right = World::ObjectScreenX(b);
    return left < right;
}
