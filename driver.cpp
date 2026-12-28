#include "driver.h"

IDriver theDriver;

Driver::Driver()
{
}

Driver::~Driver()
{
}

IDriver& TheDriver()
{
    return theDriver;
}