namespace GUI { class GDebugAllocator; extern GDebugAllocator g_scaleformDebugAllocator; }
class GDebugAllocator { public: static int vftable; };
// FUNCTION: 0x00AD5B90
void FUN_00AD5B90() { *(int*)&GUI::g_scaleformDebugAllocator = (int)&GDebugAllocator::vftable; }
