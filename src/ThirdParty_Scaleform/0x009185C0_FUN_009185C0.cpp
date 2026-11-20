struct Third { int pad[18]; };
struct Second { int pad[7]; void* next; };
struct First { int pad[4]; Second* next; };
class GFxMovieDefImpl { public: int pad[7]; First* field_0x1C; int* vfunction17(); };
// FUNCTION: 0x009185C0
int* GFxMovieDefImpl::vfunction17() { void* p = field_0x1C->next->next; int* q = (int*)((char*)p + 0x48); return *q ? q : 0; }
