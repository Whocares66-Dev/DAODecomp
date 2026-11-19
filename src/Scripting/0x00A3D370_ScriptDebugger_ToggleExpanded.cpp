namespace std {
    class wstring {
    public:
        char pad[28];
        wstring();
        wstring(const wchar_t* s);
        ~wstring();
    };
}

namespace ECBase {
    class ECString {
    public:
        void* p;
        bool operator==(void* other);
    };
}

class ScriptDebugger {
public:
    void ToggleExpanded(std::wstring name);
private:
    char pad[0x7c];
    int count;
    int* flagsA;
    int* unk84;
    int* flagsB;
    char pad2[0x98 - 0x8c];
    ECBase::ECString* names;
};

// FUNCTION: 0x00A3D370
void ScriptDebugger::ToggleExpanded(std::wstring name)
{
    int i = 0;
    if (count > 0) {
        int j = 0;
        do {
            if (flagsA[i] == 0) {
                if (((ECBase::ECString*)((char*)names + j))->operator==(&name)) {
                    flagsB[i] = (flagsB[i] != 1);
                }
            }
            ++i;
            j += 0x1c;
        } while (i < count);
    }
}
