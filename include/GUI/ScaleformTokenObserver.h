#pragma once

#include "Messages/Observer.h"

namespace std {
class wstring {
public:
    char unk0[0x1c];
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    wstring* append(const void* arg);
    wstring& operator=(const wstring& other);
};
}

namespace std {
template<class K, class V> class map {
public:
    V& operator[](const K* key);
};
}
namespace stdext {
template<class K, class V> class hash_map {
public:
    V& operator[](const K* key);
};
}

class GuiMovie {
public:
    char pad0[0x3c];
    stdext::hash_map<std::wstring, void*> objects;
    char pad1[0x84 - 0x3c - sizeof(stdext::hash_map<std::wstring, void*>)];
    std::map<unsigned int, void*> observersById;
    char pad2[0x98 - 0x84 - sizeof(std::map<unsigned int, void*>)];
    unsigned int nextObserverId;
    void QueueTokenValue(unsigned int id, void* value);
    bool HasTokenObserver(std::wstring* label);
    bool HasTokenObserverWithID(unsigned int id);
    unsigned int AddTokenObserverWithID(unsigned int id, std::wstring* tokenPath, float delay);
    unsigned int AddTokenObserver(std::wstring* label, std::wstring* tokenPath, std::wstring* extra);
};

namespace SmartData {
class TokenStringObserver : public Messages::Observer {
public:
    virtual void OnNotify(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringObserver();
    virtual void UpdateValue();
    void Refresh();
    std::wstring text;
    char pad30[0x0C];
    float delay;
    float elapsed;
};

class TokenStringReplacer : public TokenStringObserver {
public:
    TokenStringReplacer(void* path, float period);
    virtual ~TokenStringReplacer();
    virtual void UpdateValue();
    virtual void OnTokenChanged(void* value);
};
}

namespace GUI {
class ScaleformTokenObserver : public SmartData::TokenStringReplacer {
public:
    ScaleformTokenObserver(GuiMovie* movie, std::wstring* label, unsigned int id, std::wstring* tokenPath, std::wstring* extra, float delay);
    virtual ~ScaleformTokenObserver();
    virtual void OnTokenChanged(void* value);
    void Rebind(const std::wstring& label);

    char pad44[0x1C];
    GuiMovie* movie;
    std::wstring label;
    std::wstring other80;
    unsigned int id;
};
}
