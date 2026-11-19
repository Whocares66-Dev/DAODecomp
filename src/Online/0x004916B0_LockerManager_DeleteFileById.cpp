namespace std {
class wstring {
public:
    int hdr[3];
    wchar_t buf[8];
    wstring(const char* text);
    ~wstring();
};
}

class ScriptBackend {
public:
    int ForScript_StringToInt();
};

int FUN_00A1D9B0(int v);
void FUN_00A1DD60(int a, int b);

class LockerManager {
public:
    char pad0[0x20];
    int unk20;

    void DeleteFileById(int id);
};

// FUNCTION: 0x004916B0
void LockerManager::DeleteFileById(int id)
{
    if (unk20 != 0) {
        char* obj = (char*)FUN_00A1D9B0(unk20);
        if (obj != 0 && *(int*)(obj + 0x60) > 0) {
            for (int i = 0; i < *(int*)(obj + 0x60); ++i) {
                std::wstring s((const char*)(obj + 0x1c0 + i * 0x194));
                if (((ScriptBackend*)&s)->ForScript_StringToInt() == id) {
                    FUN_00A1DD60(unk20, i);
                    break;
                }
            }
        }
    }
}
