#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
template<> std::basic_string<unsigned short>& std::basic_string<unsigned short>::append(const unsigned short*);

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

namespace std {
template<>
class vector<Online::EntitlementInfo> : public _Vector_val<Online::EntitlementInfo, allocator<Online::EntitlementInfo> > {
    typedef Online::EntitlementInfo value_type;
    value_type* first;
    value_type* last;
    value_type* capacity;
public:
    static value_type s_default;
    __forceinline unsigned size() const {
        unsigned count = 0;
        if (first) count = static_cast<unsigned>(last - first);
        return count;
    }
    __forceinline value_type& At(unsigned i) {
        if (i < size()) {
            if (!(i < size())) _invalid_parameter_noinfo();
            return first[i];
        }
        return s_default;
    }
};
}

namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    unsigned GetCount();
    __forceinline unsigned size() const {
        unsigned count = 0;
        if (this->_Myfirst) count = static_cast<unsigned>(this->_Mylast - this->_Myfirst);
        return count;
    }
    __forceinline T& operator[](unsigned i) {
        if (i < this->size()) {
            if (!(i < this->size())) _invalid_parameter_noinfo();
            return this->_Myfirst[i];
        }
        return s_default;
    }
};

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
    void SendOnlineTelemetry(unsigned category, unsigned event, const ECBase::ECString& detail, int flags);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class AddInsManager {
public:
    ECBase::ECDynArray<ECBase::AddInRecord> records0;
    void Disable(const String& name, unsigned char recurse, unsigned char noApply);
    void ApplyChanges();
};

#pragma strict_gs_check(on)
// FUNCTION: 0x005F6190
void AddInsManager::Disable(const String& name, unsigned char recurse, unsigned char noApply)
{
    if (!noApply && g_clientExoApp) {
        ModuleResourceManager* manager = g_clientExoApp->moduleResourceManager;
        if (manager) manager->UnloadModuleResources();
    }
    for (unsigned i = 0; i < records0.GetCount(); ++i) {
        if (records0[i].uid.ToLowerAscii() == name.ToLowerAscii()) {
            if (records0[i].enabled) {
                records0[i].unk16C = true;
                records0[i].enabled = false;
            }
            if (recurse == 1) {
                for (unsigned j = 0; j < records0.GetCount(); ++j) {
                    for (unsigned k = 0; k < records0[j].prerequisites.size(); ++k) {
                        if (records0[j].prerequisites.At(k).uid.ToLowerAscii() == name.ToLowerAscii())
                            Disable(records0[j].uid, 1, 1);
                    }
                }
            }
        }
    }
    if (!noApply) ApplyChanges();
    if (EclipseGame::Get()) {
        ECBase::ECString detail = const_cast<String&>(name).Left(13);
        ((std::basic_string<unsigned short>*)&detail)->append((const unsigned short*)L"/0");
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x50414354, detail, 0);
    }
}

