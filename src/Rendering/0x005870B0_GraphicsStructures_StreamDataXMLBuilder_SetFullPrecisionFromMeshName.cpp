namespace std {
class wstring {
public:
    int find(const wchar_t* s, unsigned int pos);
    ~wstring();
    wchar_t buf[8];
    int pad0[3];
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    static void SetFullPrecisionFromMeshName(void* resourceName);
    static char s_fullPrecisionPositions;
};
}

// FUNCTION: 0x005870B0
void GraphicsStructures::StreamDataXMLBuilder::SetFullPrecisionFromMeshName(void* resourceName)
{
    static const wchar_t s_nameTagUhm[] = L"";
    static const wchar_t s_nameTagUem[] = L"";
    static const wchar_t s_nameTagUlm[] = L"";
    static const wchar_t s_nameTagUhmBas[] = L"";
    static const wchar_t s_nameTagUemBas[] = L"";
    static const wchar_t s_nameTagUlmBas[] = L"";
    static const wchar_t s_nameTagHar[] = L"";
    static const wchar_t s_nameTagUh[] = L"";
    static const wchar_t s_nameTagUl[] = L"";
    static const wchar_t s_nameTagUe[] = L"";
    std::wstring name = ((String*)resourceName)->ToLowerAscii();
    if (name.find(s_nameTagUhm, 0) == -1) {
        if (name.find(s_nameTagUem, 0) == -1) {
            if (name.find(s_nameTagUlm, 0) == -1) {
                if (name.find(s_nameTagUhmBas, 0) == -1) {
                    if (name.find(s_nameTagUemBas, 0) == -1) {
                        if (name.find(s_nameTagUlmBas, 0) == -1) {
                            if (name.find(s_nameTagHar, 0) == -1) {
                                if (name.find(s_nameTagUh, 0) == -1) {
                                    if (name.find(s_nameTagUl, 0) == -1) {
                                        if (name.find(s_nameTagUe, 0) == -1) {
                                            s_fullPrecisionPositions = 0;
                                            return;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    s_fullPrecisionPositions = 1;
}
