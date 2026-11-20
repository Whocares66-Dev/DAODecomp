typedef int (__thiscall *CountFn)(void*);
typedef void* (__thiscall *AtFn)(void*, int);
typedef void (__thiscall *InvokeFn)(void*);

// Invokes the virtual operation on each item in the embedded list.
// FUNCTION: 0x00437150
void __fastcall FUN_00437150(void* object)
{
    void* list = (char*)object + 0x24;
    for (int i = 0; i < ((CountFn)(*(void***)list)[1])(list); ++i) {
        void* item = ((AtFn)(*(void***)list)[3])(list, i);
        ((InvokeFn)(*(void***)item)[11])(item);
    }
}
