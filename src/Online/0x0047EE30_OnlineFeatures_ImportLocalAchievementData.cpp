// best attempt, score 760 (0 = match), Claude Haiku (subscription): Best score 760 (first difference at +0x2: frame sub esp,0x78 vs original 0x74; my compile spills `this` to [esp+0xc] at entry, so the frame is 4 bytes too big). Original register use: this=edi, buf=ebp, len=ebx, pcVar5=esi, local_70 kept in memory [esp+0x14]; mine has this=ebp, buf=edi. Early-return condition written as one `if (buf==0 || len==0 || (sscanf(...), local_64<2)) return 0;` gives the shared exit the original has (splitting it duplicated the exit). Loop shape: `if (local_70 != 0) do { ... } while (local_70 != 0);` with goto LAB at the bottom, the unkE0 blocks (FUN_0041E250 called 3 times, vtable +0x3c then +0x8 / +0x4 with this+4) and the ECDynArray<Achievement> loop (first at +0x6EF4, last at +0x6EF8, element 0x124, FUN_004C3AE0 on the element at +0 in the first loop and at +0x1c after) match in shape. Tried without change to score: char* vs void* buf parameter, local_6c initialised at declaration, arrays declared before the temp std::string, bool match flags. Unresolved: why this is spilled and not kept in edi, which pushes ebx,ebp,edi order; the second loop's ternary duplicates the bounds test (jump threading). Stand-ins: FUN_0041E250 returns an unnamed interface (IfaceA with slot 0x3c returning IfaceB); ECMemory::operator_delete name not verified against the library. Suspect a source shape for `this` and `buf` allocation; try swapping which of this/buf is first referenced, or a local copy of the object pointer.
// Candidate for 0x0047EE30 OnlineFeatures::ImportLocalAchievementData. Check: python tools/daocheck.py <this file>
#include <stdio.h>
#include <string.h>

namespace ECMemory {
void __cdecl operator_delete(void* p);
}

namespace std {
struct string {
    int unk0;
    union { char buf[16]; char* ptr; } data;
    unsigned size_, capacity18;
};
struct wstring {
    int pad[7];
    // Exposes the ABI's hidden result pointer so both conversions reuse one buffer.
    string* FUN_004C3AE0(string* result);
};
}
struct Achievement {
    std::wstring name;
    std::wstring status;
    int pad38[(0x124-0x38)/4];
};
namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad0;
    T* first;
    T* volatile last;
    unsigned size() const volatile { T* start = first; return start == 0 ? 0 : (unsigned)(last - start); }
    static T s_default;
};
}

// unknown interfaces returned by FUN_0041E250 (slot 0x3C returns the second one)
class IfaceB {
public:
    virtual void b00();
    virtual void b04(void* p);
    virtual void b08(void* p);
};

class IfaceA {
public:
    virtual void a00();
    virtual void a04();
    virtual void a08();
    virtual void a0C();
    virtual void a10();
    virtual void a14();
    virtual void a18();
    virtual void a1C();
    virtual void a20();
    virtual void a24();
    virtual void a28();
    virtual void a2C();
    virtual void a30();
    virtual void a34();
    virtual void a38();
    virtual IfaceB* a3C();
};

IfaceA* FUN_0041E250();

class OnlineFeatures {
public:
    void* ImportLocalAchievementData(char* buf, int len);
    unsigned char SendOnlineRecords(void* data, int count);
private:
    char pad0[0xE0];
    unsigned char unkE0;
    char pad1[0x6EF0 - 0xE1];
    ECBase::ECDynArray<Achievement> achievements;
};

// FUNCTION: 0x0047EE30
void* OnlineFeatures::ImportLocalAchievementData(char* buf, int len)
{
    // (declarations as in the packet)
    char* pcStack_74;
    char* local_70;
    void* local_6c;
    int local_68;
    int local_64;
    char acStack_44[32];
    char acStack_24[32];
    std::string auStack_60;

    if (buf == 0 || len == 0 || (sscanf(buf, "%d", &local_64), local_64 < 2)) return 0;
    char* pcVar5 = buf + 0x80;
    buf[len - 1] = 0;
    local_6c = 0;
    local_70 = strstr(pcVar5, "@");
    if (unkE0 != 0 && FUN_0041E250() != 0) {
        if (FUN_0041E250()->a3C() != 0) {
            FUN_0041E250()->a3C()->b08((char*)this + 4);
        }
    }
    if (local_70 != 0) {
        do {
            *local_70 = '\0';
            local_68 = 0;
            char* pcVar2 = strstr(pcVar5, ";");
            *pcVar2 = '\0';
            sscanf(pcVar5, "%32s", acStack_44);
            pcVar5 = strstr(pcVar2 + 1, ";");
            *pcVar5 = '\0';
            sscanf(pcVar2 + 1, "%32s", acStack_24);
            sscanf(pcVar5 + 1, "%d", &local_68);
            unsigned uVar6 = 0;
            if (0 < local_68) {
                pcStack_74 = 0;
                for (;;) {
                    if (uVar6 >= achievements.size()) goto LAB_0047f0d1;
                    char* elem;
                    if (uVar6 < achievements.size()) {
                        elem = (char*)achievements.first + (int)pcStack_74;
                    } else {
                        elem = (char*)&ECBase::ECDynArray<Achievement>::s_default;
                    }
                    std::string* r = ((Achievement*)elem)->name.FUN_004C3AE0(&auStack_60);
                    if (r->capacity18 >= 0x10) {
                        pcVar5 = r->data.ptr;
                    } else {
                        pcVar5 = (char*)r + 4;
                    }
                    bool match = _stricmp(pcVar5, acStack_44) == 0;
                    if (auStack_60.capacity18 >= 0x10) {
                        ECMemory::operator_delete(auStack_60.data.ptr);
                    }
                    if (match == true) break;
                    uVar6 = uVar6 + 1;
                    pcStack_74 = pcStack_74 + 0x124;
                }
                char* elem2;
                if (uVar6 < achievements.size()) {
                    elem2 = (char*)achievements.first + uVar6 * 0x124;
                } else {
                    elem2 = (char*)&ECBase::ECDynArray<Achievement>::s_default;
                }
                std::string* r2 = ((Achievement*)elem2)->status.FUN_004C3AE0(&auStack_60);
                if (r2->capacity18 >= 0x10) {
                    pcVar5 = r2->data.ptr;
                } else {
                    pcVar5 = (char*)r2 + 4;
                }
                bool match2 = _stricmp(pcVar5, acStack_24) == 0;
                if (auStack_60.capacity18 >= 0x10) {
                    ECMemory::operator_delete(auStack_60.data.ptr);
                }
                if (!match2) {
                    pcStack_74 = acStack_44;
                    unsigned char uVar1 = SendOnlineRecords(&pcStack_74, 1);
                    if (uVar1 == 1) {
                        local_6c = (char*)local_6c + 1;
                    }
                }
            }
        LAB_0047f0d1:
            pcVar5 = local_70 + 1;
            local_70 = strstr(pcVar5, "@");
        } while (local_70 != 0);
    }
    if (unkE0 != 0 && FUN_0041E250() != 0) {
        if (FUN_0041E250()->a3C() != 0) {
            FUN_0041E250()->a3C()->b04((char*)this + 4);
        }
    }
    return local_6c;
}


