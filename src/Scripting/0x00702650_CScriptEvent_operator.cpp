namespace std {
class wstring {
public:
    void operator=(const wstring& other);
    int pad[7];
};
}

class CScriptEvent {
public:
    int pad0;
    void* dataPtr[7];
    int type;
    unsigned creator;
    unsigned target;
    std::wstring ownScript;
    void* resourceNames;
    void* attachedPointers;

    CScriptEvent& operator=(const CScriptEvent& source);
};

// FUNCTION: 0x00702650
CScriptEvent& CScriptEvent::operator=(const CScriptEvent& source)
{
    dataPtr[0] = source.dataPtr[0];
    dataPtr[1] = source.dataPtr[1];
    dataPtr[2] = source.dataPtr[2];
    dataPtr[3] = source.dataPtr[3];
    dataPtr[4] = source.dataPtr[4];
    dataPtr[5] = source.dataPtr[5];
    dataPtr[6] = source.dataPtr[6];
    type = source.type;
    creator = source.creator;
    target = source.target;
    ownScript = source.ownScript;
    resourceNames = source.resourceNames;
    attachedPointers = source.attachedPointers;
    return *this;
}
