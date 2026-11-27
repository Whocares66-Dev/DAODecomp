#include <windows.h>
#include "ECBase/ECString.h"
#include "ECBase/ECList.h"
#include "ECResMan/ResMan.h"
#include "ECResMan/NameList.h"
#include "G2DA.h"
#include "GdaStore.h"

extern wchar_t DAT_00ADEE0C[];

template<> void std::list<ECBase::ECString>::sort();
template<> inline __declspec(noinline) std::pair<std::list<ECBase::ECString>::iterator, bool>::pair() : first(), second() {}
template<> inline __declspec(noinline) C2DASource*& std::map<unsigned int, C2DASource*>::operator[](const unsigned int& _Keyval)
{
    iterator _Where = this->lower_bound(_Keyval);
    if (_Where == this->end() || this->comp(_Keyval, this->_Key(_Where._Mynode())))
        _Where = this->insert(_Where, value_type(_Keyval, mapped_type()));
    return ((*_Where).second);
}

template<class T>
T* ECBase::ECList<T>::GetFirst(Cursor* cursor)
{
    if (!this->empty()) {
        cursor->first = this->begin();
        cursor->second = true;
        return &*cursor->first;
    }
    cursor->second = false;
    return &unkC;
}

template<class T>
T* ECBase::ECList<T>::GetNext_0xC(Cursor* cursor)
{
    if (cursor->second) {
        ++cursor->first;
        if (cursor->first == this->end()) {
            cursor->second = false;
        } else {
            return &*cursor->first;
        }
    }
    return &unkC;
}

// FUNCTION: 0x004E0EA0
int GdaStore::LoadEnvironmentTables()
{
    Sleep(100);
    ECResMan::NameList names((ECBase::ECString()));
    ECResMan::Manager()->ListNames(&names, L"", L"GDA", 0, L"ENV:");
    names.sort();
    ECResMan::NameList::Cursor r;
    names.GetFirst(&r);
    while (r.second) {
        ECBase::ECString* w = r.second ? &*r.first : &names.unkC;
        unsigned len = w->GetLength();
        if (len != 0) {
            ECBase::ECString tmp = w->CheckedSubstring(0, len - 4);
            unsigned key = tmp.Trim(DAT_00ADEE0C).ToLowerAscii().Crc32();
            G2DA* obj = new G2DA(*w);
            if (obj->Load()) {
                environmentTables[key] = obj;
            } else {
                delete obj;
            }
        }
        names.GetNext_0xC(&r);
    }
    return 1;
}
