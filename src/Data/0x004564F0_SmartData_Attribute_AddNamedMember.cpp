unsigned int __cdecl Crc32Wide(void* data, int length);

namespace SmartData { class IAttribute; }

namespace ECBase {
template <class K> class ECHashParams {};
template <class K, class V, class P> class ECHashMap {};
}

namespace SmartData {
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C(unsigned int crc, void* attribute);
    virtual void vf10();
    virtual void vf14(void* name, unsigned int crc);
    void AddNamedMember(void* name, void* attribute);
};
}

// FUNCTION: 0x004564F0
template <>
void SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::AddNamedMember(void* name, void* attribute)
{
    unsigned int* nm = (unsigned int*)name;
    int len = nm[5];
    void* data;
    if (nm[6] >= 8)
        data = (void*)nm[1];
    else
        data = (char*)nm + 4;
    unsigned int crc = Crc32Wide(data, len);
    this->vf0C(crc, attribute);
    this->vf14(name, crc);
}
