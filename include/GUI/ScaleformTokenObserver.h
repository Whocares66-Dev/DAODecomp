#pragma once

#include "Messages/Observer.h"

namespace std {
class wstring {
public:
    int unk0[7];
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class GuiMovie {
public:
    void QueueTokenValue(unsigned int id, void* value);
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
