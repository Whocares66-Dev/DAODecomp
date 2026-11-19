// Candidate for 0x0081C7B0 Physics::GetShapeOwner

namespace Physics {
// FUNCTION: 0x0081C7B0
void* __cdecl GetShapeOwner(void* shape) {
    if (shape != 0) {
        void* link = *(void**)((char*)shape + 4);
        if (link != 0) {
            return *(void**)link;
        }
    }
    return 0;
}
}
