#pragma once

#include "idriver.h"

#include <atomic>
#include <mutex>
#include <string>
#include <thread>

class Driver final
    : public IDriver
{
    std::string _copyright;
    std::string _name;

    std::atomic<bool> _running{ false };
    std::atomic<bool> _stopping{ false };

    std::mutex _mutex;
    std::thread _thread;

    void Init();
    void Reset();

    //  Inner control layer. Reused by Win32 Service.

    bool Initialize(int argc, char* argv[]);
    void Mainline();
    void Finalize();

    //  Outer control layer. Identifies run characteristics.

    bool Start(int argc, char* argv[]);
    void Service(int argc, char* argv[]);
    void Stop();

public:
    Driver();
    ~Driver();

    void Copyright(const char* copyright) override;
    void Name(const char* name) override;

    bool Running();
    void Running(bool running);
    bool Stopping();
    void Stopping(bool stopping);

    void Run(int argc, char* argv[]) override;
};