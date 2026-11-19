class CVirtualMachineStack {
public:
    void CopyValue(int tag, void* source, void* destination);
};

class ScriptStackValue {
public:
    void Init(int tag, void* source, CVirtualMachineStack* ownerStack);

    int tag;
    void* value;
    CVirtualMachineStack* owner;
};

static volatile int g_sink;

__declspec(noinline) void CVirtualMachineStack::CopyValue(int tag, void* source, void* destination) {
    g_sink = tag;
}

// FUNCTION: 0x00A2DB10
void ScriptStackValue::Init(int tag, void* source, CVirtualMachineStack* ownerStack)
{
    this->tag = tag;
    this->owner = ownerStack;
    ownerStack->CopyValue(tag, source, &this->value);
}
