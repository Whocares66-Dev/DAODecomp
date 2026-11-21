namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    bool operator==(const ECString& other);
};
}

class ScriptVariableNames {
public:
    static int s_instance;
};

void* FUN_004C08D0(void* table, int key);

class ScriptVariableKey {
public:
    void* table;
    int mode;
    ECBase::ECString GetName();
    bool operator==(ScriptVariableKey* other);
};

// FUNCTION: 0x00702970
bool ScriptVariableKey::operator==(ScriptVariableKey* other)
{
    if (this->mode == other->mode && this->table == other->table) {
        return true;
    }
    if (this->table != other->table) {
        int m1 = this->mode;
        void* p = this->table;
        if (p == 0) {
            p = &ScriptVariableNames::s_instance;
        }
        int a = *(int*)((char*)FUN_004C08D0(p, m1) + 8);
        int m2 = other->mode;
        void* q = other->table;
        if (q == 0) {
            q = &ScriptVariableNames::s_instance;
        }
        int b = *(int*)((char*)FUN_004C08D0(q, m2) + 8);
        if (a == b) {
            void* p3 = this->table;
            int m3 = this->mode;
            if (p3 == 0) {
                p3 = &ScriptVariableNames::s_instance;
            }
            if (*(int*)((char*)FUN_004C08D0(p3, m3) + 0x28) == 0) {
                void* q3 = other->table;
                int m4 = other->mode;
                if (q3 == 0) {
                    q3 = &ScriptVariableNames::s_instance;
                }
                if (*(int*)((char*)FUN_004C08D0(q3, m4) + 0x28) == 0) {
                    return true;
                }
            }
            return GetName() == other->GetName();
        }
    }
    return false;
}
