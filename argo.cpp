#include <iostream>
#include <string>

using namespace std;

//  Program control enters at main after any global instances in the library are
//  constructed. The program prefers stdcall on 32-bit but main must be __cdecl.

int __cdecl main(int argc, char* argv[])
{
    //  If "treat warnings as errors" (/WX) is set, then an unused function
    //  parameter warning causes compilation to fail.

    (void)argc;
    (void)argv;

    //  If the program is running in a console window, network traffic handling
    //  occurs on a separate thread. Here on the main thread, we wait for the
    //  user to enter "exit" to end the program. Note that std::getline can
    //  return false and exit the "while" loop if Ctrl+C is entered.

    string line;
    while (getline(cin, line)) {
        if (line == "exit") {
            break;
        }
    }
    return 0;
}
