struct GASCFunctionObject { ~GASCFunctionObject() throw(); };
struct GFxASMouseListener { virtual ~GFxASMouseListener() throw() {} };
template<class T> struct GArrayDataBase { void* value; void Clear() throw(); void FUN_00924580(int) throw(); };
struct State;
void __fastcall FUN_00980BF0(State*) throw();

namespace GMemory { void __stdcall Free(void*) throw(); }
// Cleans up the fields and destroys the listener and function object.
// FUNCTION: 0x009C02A0
void __fastcall FUN_009C02A0(GASCFunctionObject* object) {
    char* p = (char*)object;
    FUN_00980BF0((State*)(p + 0x50));
    ((GArrayDataBase<int>*)(p + 0x44))->Clear();
    GArrayDataBase<int>* data = (GArrayDataBase<int>*)(p + 0x38);
    data->FUN_00924580(0);
    if (data->value) GMemory::Free(data->value);
    GFxASMouseListener* listener = object ? (GFxASMouseListener*)(p + 0x34) : 0;
    listener->GFxASMouseListener::~GFxASMouseListener();
    object->GASCFunctionObject::~GASCFunctionObject();
}

