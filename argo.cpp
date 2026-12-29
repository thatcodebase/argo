#include "idriver.h"
#include "argo.h"

#include <iostream>
#include <string>

using namespace std;

//  Program control enters at main after any global instances in the library are
//  constructed. The program prefers stdcall on 32-bit but main must be __cdecl.

int __cdecl main(int argc, char* argv[])
{
    //  The singleton Driver is constructed in the Argo library. Obtain a
    //  reference to it and set its members to application-layer values.

    IDriver& driver = TheDriver();

    //  Set driver variables specific to the application.

    driver.Copyright(app::copyright);
    driver.Name(app::name);

    //  Run the program. Note that if a Win32 service or daemon is started,
    //  this thread will exit now.

    driver.Run(argc, argv);

    //  TODO: Return an application error from the logger when available.

    return 0;
}