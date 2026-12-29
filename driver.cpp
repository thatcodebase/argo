#include "driver.h"

#include <iostream>
#include <string>

namespace driver {
    enum {
        stopwait = 100
    };
    namespace command {
        constexpr const char* exit = "exit";
    };
}

using namespace std;

Driver theDriver;

Driver::Driver()
{
    Init();
}

Driver::~Driver()
{
    Reset();
}

void Driver::Init()
{
    //  Set members to any default values.
}

void Driver::Reset()
{
    //  Release member storage.

    string().swap(_copyright);
    string().swap(_name);

    //  Set members to any default values in case of reuse.

    Init();
}

void Driver::Copyright(const char* copyright)
{
    lock_guard<mutex> lock(_mutex);
    if (copyright) {
        _copyright = copyright;
    } else {
        string().swap(_copyright);
    }
}

void Driver::Name(const char* name)
{
    lock_guard<mutex> lock(_mutex);
    if (name) {
        _name = name;
    } else {
        string().swap(_name);
    }
}

bool Driver::Running()
{
    return _running.load(memory_order_relaxed);
}

void Driver::Running(bool running)
{
    _running.store(running, memory_order_relaxed);
}

bool Driver::Stopping()
{
    return _stopping.load(memory_order_relaxed);
}

void Driver::Stopping(bool stopping)
{
    _stopping.store(stopping, memory_order_relaxed);
}

bool Driver::Initialize(int argc, char* argv[])
{
    //  Initialize will setup UDP and TCP listeners and a set of channels to
    //  maintain connection state.

    (void)argc;
    (void)argv;

    return true;
}

void Driver::Mainline()
{
    //  Mainline will check for incoming connections and process each active
    //  channel through its current state, load balancing on select().

    //  For now, simply sleep until networking is implemented.

    while (!Stopping()) {
        this_thread::sleep_for(chrono::milliseconds(1));
    }
}

void Driver::Finalize()
{
    //  Finalize will close and release network resources
}

bool Driver::Start(int argc, char* argv[])
{
    //  If we are installing, uninstalling, or running as a service, we return
    //  false so that the current thread (or forked process) may complete.

    //  For now, we will return true to run as a foreground console app.

    (void)argc;
    (void)argv;

    return true;
}

void Driver::Service(int argc, char* argv[])
{
    //  The inner logic loop for the networking thread is common whether the
    //  app is running as a console app, daemon, or Win32 service.

    Running(true);
    if (Initialize(argc, argv)) {
        Mainline();
    }
    Finalize();
    Running(false);
}

void Driver::Stop()
{
    //  Signal the network thread to stop.

    Stopping(true);

    //  Wait up to a fixed maximum duration for the network thread to respond.

    for (int n = driver::stopwait; n && Running(); --n) {
        this_thread::sleep_for(chrono::milliseconds(10));
    }

    //  If we have exitied the running state, join the thread if possible.

    if (!Running()) {
        if (_thread.joinable()) {
            _thread.join();
        }
    }
}

void Driver::Run(int argc, char* argv[])
{
    //  Check the configuration and either install or uninstall the service,
    //  start the app as a Win32 service or Linux daemon and exit now or
    //  continue if we are running in the foreground.

    if (!Start(argc, argv)) {
        return;
    }

    //  For now, run the network logic on a thread. Note that for a Win32
    //  service or forked daemon, this logic will differ.

    _thread = std::thread([=] {
        Service(argc, argv);
    });

    //  If the program is running in a console window, network traffic handling
    //  occurs on a separate thread. Here on the main thread, we wait for the
    //  user to enter "exit" to end the program. Note that std::getline can
    //  return false and exit the "while" loop if Ctrl+C is entered.

    string line;
    while (getline(cin, line)) {
        if (line == driver::command::exit) {
            break;
        }
    }

    //  Signal the network thread to terminate before exiting.

    Stop();
}

IDriver& TheDriver()
{
    return theDriver;
}