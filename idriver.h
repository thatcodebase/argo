#pragma once

#include "iapi.h"

//  The public IDriver struct is privately implemented.

struct IDriver
{
    virtual void Copyright(const char* copyright) = 0;
    virtual void Name(const char* name) = 0;
    virtual void Run(int argc, char* argv[]) = 0;
};

EXPORT IDriver& TheDriver();