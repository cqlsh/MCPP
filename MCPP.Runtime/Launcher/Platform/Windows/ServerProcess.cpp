// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Runtime/Launcher/ServerProcess.hpp"

#include <array>
#include <bit>
#include <expected>
#include <memory>
#include <string>

#include <Windows.h>

namespace MCPP::Runtime::Launcher
{
    namespace
    {
        struct HandleCloser
        {
            void operator()(HANDLE handle) const
            {
                CloseHandle(handle);
            }
        };

        using Handle = std::unique_ptr<void, HandleCloser>;

        std::unexpected<std::string> Fail(const std::string& reason)
        {
            return std::unexpected(reason + ": error " + std::to_string(GetLastError()));
        }

        bool TieToLauncher(HANDLE job, HANDLE process)
        {
            JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
            limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;

            return SetInformationJobObject(job, JobObjectExtendedLimitInformation, &limits, sizeof(limits)) != FALSE &&
                AssignProcessToJobObject(job, process) != FALSE;
        }

        bool LoadBedrock(HANDLE process)
        {
            constexpr auto LibraryName = std::to_array(L"MCPP.Bedrock.dll");

            void* const name = VirtualAllocEx(
                process, nullptr, sizeof(LibraryName), MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE
            );

            if (WriteProcessMemory(process, name, LibraryName.data(), sizeof(LibraryName), nullptr) == FALSE)
            {
                return false;
            }

            const auto load = std::bit_cast<LPTHREAD_START_ROUTINE>(&LoadLibraryW);
            const Handle thread{CreateRemoteThread(process, nullptr, 0, load, name, 0, nullptr)};
            DWORD library = 0;

            const bool isLoaded = thread != nullptr &&
                WaitForSingleObject(thread.get(), INFINITE) == WAIT_OBJECT_0 &&
                GetExitCodeThread(thread.get(), &library) != FALSE &&
                library != 0;

            VirtualFreeEx(process, name, 0, MEM_RELEASE);

            return isLoaded;
        }

        BOOL WINAPI LeaveToServer(DWORD /*signal*/)
        {
            return TRUE;
        }
    }

    std::expected<int, std::string> ServerProcess::Run()
    {
        SetErrorMode(SEM_FAILCRITICALERRORS);

        const Handle job{CreateJobObjectW(nullptr, nullptr)};
        STARTUPINFOW startup{};
        PROCESS_INFORMATION information{};
        startup.cb = sizeof(startup);

        const bool isCreated = CreateProcessW(
            L"bedrock_server.exe", nullptr, nullptr, nullptr, TRUE, CREATE_SUSPENDED, nullptr, nullptr,
            &startup, &information
        ) != FALSE;

        if (!isCreated)
        {
            return Fail("bedrock_server.exe could not be started");
        }

        const Handle process{information.hProcess};
        const Handle thread{information.hThread};

        if (!TieToLauncher(job.get(), process.get()))
        {
            const std::unexpected<std::string> failure = Fail("bedrock_server.exe could not be prepared");
            TerminateProcess(process.get(), 1);

            return failure;
        }

        if (!LoadBedrock(process.get()))
        {
            return std::unexpected("MCPP.Bedrock.dll could not be loaded");
        }

        SetConsoleCtrlHandler(&LeaveToServer, TRUE);

        DWORD exitCode = 0;
        const bool hasEnded = ResumeThread(thread.get()) == 1 &&
            WaitForSingleObject(process.get(), INFINITE) == WAIT_OBJECT_0 &&
            GetExitCodeProcess(process.get(), &exitCode) != FALSE;

        if (!hasEnded)
        {
            return Fail("bedrock_server.exe could not be run");
        }

        return std::bit_cast<int>(exitCode);
    }
}