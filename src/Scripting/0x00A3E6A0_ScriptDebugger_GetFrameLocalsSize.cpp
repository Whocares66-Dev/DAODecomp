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
        char EqualsNoCase(const wchar_t* s);
    };
}

extern const short DAT_00b58d3c;

class ScriptDebugger {
public:
    char pad0[0x34];
    int unk34;
    char* unk38;
    int* unk3C;
    int* unk40;
    char* unk44;
    char* unk48;
    int unk4C;
    int unk50;
    int* unk54;
    int* unk58;
    int unk5C;
    int unk60;
    unsigned int GetTypeSize(void* type);
    int GetFrameLocalsSize(int file, int offset);
};

// FUNCTION: 0x00A3E6A0
int ScriptDebugger::GetFrameLocalsSize(int file, int offset)
{
    int iVar4;
    int local_4 = 0;
    int iVar5;
    for (iVar5 = 0; iVar5 < unk50; iVar5 = iVar5 + 1) {
        int iVar1 = unk58[iVar5];
        if (iVar1 != -1) {
            if (offset >= unk54[iVar5] && offset <= iVar1) {
                local_4 = local_4 + GetTypeSize((void*)(unk60 + iVar5 * 0x1c));
            }
        } else {
            iVar1 = unk54[iVar5];
            if (iVar1 >= unk3C[file] && iVar1 < unk40[file]) {
                local_4 = local_4 + GetTypeSize((void*)(unk60 + iVar5 * 0x1c));
            }
        }

    }
    char cVar2 = ((ECBase::ECString*)(unk38 + file * 0x1c))->EqualsNoCase(L"#globals");
    if (cVar2 == 1) {
        iVar4 = 0;
        if (0 < unk34) {
            iVar5 = 0;
            do {
                cVar2 = ((ECBase::ECString*)(unk38 + iVar5))->EqualsNoCase(L"main");
                if (cVar2 == 1) {
                    cVar2 = ((ECBase::ECString*)(unk48 + iVar5))->EqualsNoCase((const wchar_t*)&DAT_00b58d3c);
                    if (cVar2 == 1) break;
                }
                iVar4 = iVar4 + 1;
                iVar5 = iVar5 + 0x1c;
            } while (iVar4 < unk34);
        }
        return local_4 + 4;
    }
    return local_4;
}
