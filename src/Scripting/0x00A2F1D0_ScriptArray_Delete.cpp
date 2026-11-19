// Candidate for 0x00A2F1D0 ScriptArray::Delete.

namespace ECMemory {
    void operator_delete(void* p);
}

class ScriptArray {
public:
    ~ScriptArray();
    static void __stdcall Delete(ScriptArray* array);
};

// FUNCTION: 0x00A2F1D0
void __stdcall ScriptArray::Delete(ScriptArray* array)
{
    if (array != 0) {
        array->~ScriptArray();
        ECMemory::operator_delete(array);
    }
}
