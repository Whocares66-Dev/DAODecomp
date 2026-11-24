#pragma once
#include "Messages/Message.h"
#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::~basic_string();




class PlayMovieMessage : public Messages::Message {
public:
    PlayMovieMessage(const std::wstring& text);
    PlayMovieMessage(const PlayMovieMessage& other);
    virtual void * GetName();
    virtual void * GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void Read(void* stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    std::wstring movieName;
};
