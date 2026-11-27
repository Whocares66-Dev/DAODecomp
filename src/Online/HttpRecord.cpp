#include "HttpManager.h"

// FUNCTION: 0x00474130
Online::HttpRecord::HttpRecord() : isPost(false), type(0) {}

// FUNCTION: 0x004750A0
Online::HttpRecord::~HttpRecord() {}

// FUNCTION: 0x00475100
Online::HttpRecord::HttpRecord(const Online::HttpRecord &other)
    : isPost(other.isPost), type(other.type), body(other.body),
      headers(other.headers) {}
