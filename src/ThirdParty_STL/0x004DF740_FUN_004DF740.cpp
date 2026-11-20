#include <list>
#include <string>
struct ListFields { int unk0; void* head; int size; };
struct Access : std::list<std::wstring> { __forceinline void* GetNode() { return _Buynode(); } };
struct ListLike { ListLike* Init(); };
// FUNCTION: 0x004DF740
ListLike* ListLike::Init() {
    ((ListFields*)this)->head = ((Access*)this)->GetNode();
    ((ListFields*)this)->size = 0;
    return this;
}
