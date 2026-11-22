extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
    int unk0;
    wchar_t buffer[8];
    unsigned length, capacity;
public:
    ~wstring();
    wstring& append(const wchar_t*);
};

template<class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* capacity;
    static T s_default;

    __forceinline unsigned size() const {
        unsigned count = 0;
        if (first) count = static_cast<unsigned>(last - first);
        return count;
    }

    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }

    __forceinline T& At(unsigned i) {
        if (i < size()) return (*this)[i];
        return s_default;
    }
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    bool operator==(const ECString& other);
    ECString Left(unsigned count) const;
};
}

class String : public ECBase::ECString {
public:
    ECBase::ECString ToLowerAscii() const;
};

namespace Online {
struct EntitlementInfo {
    String uid;
    char unk1C[0x40 - 0x1c];
};
}

namespace ECBase {
struct AddInRecord {
    char unk0[0x1c];
    String uid;
    char unk38[0x15d - 0x38];
    bool enabled;
    char unk15E[0x16c - 0x15e];
    bool unk16C;
    char unk16D[0x177 - 0x16d];
    bool unk177;
    char unk178[0x294 - 0x178];
    std::vector<Online::EntitlementInfo> prerequisites;
};

template<class T>
class ECDynArray {
public:
    std::vector<T> values;
    static T s_default;
    unsigned GetCount();

    __forceinline T& operator[](unsigned i) {
        if (i < values.size()) {
            if (!(i < values.size())) _invalid_parameter_noinfo();
            return static_cast<T* volatile&>(values.first)[i];
        }
        return s_default;
    }
};
}

class ModuleResourceManager {
public:
    void UnloadModuleResources();
};

class CClientExoApp {
public:
    char pad0[0xc0];
    ModuleResourceManager* moduleResourceManager;
};

extern CClientExoApp* g_clientExoApp;

class OnlineFeatures {
public:
    void SendOnlineTelemetry(unsigned category, unsigned event, const std::wstring& detail, int flags);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class AddInsManager {
public:
    ECBase::ECDynArray<ECBase::AddInRecord> records0;
    void EnableAddIn(const String& name, unsigned char recurse, unsigned char noApply);
    void ApplyChanges();
};

// FUNCTION: 0x005F5F40
void AddInsManager::EnableAddIn(const String& name, unsigned char recurse, unsigned char noApply)
{
    if (!noApply && g_clientExoApp) {
        ModuleResourceManager* manager = g_clientExoApp->moduleResourceManager;
        if (manager) manager->UnloadModuleResources();
    }

    for (unsigned i = 0; i < records0.GetCount(); ++i) {
        ECBase::AddInRecord& record = records0[i];
        if (record.uid.ToLowerAscii() == name.ToLowerAscii()) {
            if (!record.enabled && record.unk177) {
                record.unk16C = true;
                record.enabled = true;
            }
            if (recurse == 1) {
                for (unsigned j = 0; j < record.prerequisites.size(); ++j) {
                    EnableAddIn(record.prerequisites.At(j).uid, 1, 1);
                }
            }
        }
    }

    if (!noApply) ApplyChanges();
    if (EclipseGame::Get()) {
        ECBase::ECString detail = name.Left(13);
        detail.append(L"/1");
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x50414354, detail, 0);
    }
}
