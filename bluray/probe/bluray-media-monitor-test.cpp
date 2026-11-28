// SPDX-License-Identifier: GPL-3.0-or-later
#include <windows.h>
#include <dbt.h>
#include <atomic>
#include <cassert>

namespace {
std::atomic<unsigned> opens{0};
std::atomic<DWORD> openError{ERROR_SUCCESS};
std::atomic<DWORD> infoError{ERROR_SUCCESS};
std::atomic<DWORD> fileIndex{1};

HANDLE WINAPI OpenTestIndex(LPCWSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE) {
    ++opens;
    const DWORD error = openError.load();
    if (error) {
        SetLastError(error);
        return INVALID_HANDLE_VALUE;
    }
    return CreateEventW(nullptr, FALSE, FALSE, nullptr);
}

BOOL WINAPI GetTestIdentity(HANDLE, LPBY_HANDLE_FILE_INFORMATION info) {
    // Fail one metadata request, then allow the next fresh handle to succeed.
    const DWORD error = infoError.exchange(ERROR_SUCCESS);
    if (error) {
        SetLastError(error);
        return FALSE;
    }
    *info = {};
    info->nFileIndexLow = fileIndex.load();
    return TRUE;
}

template<class Predicate>
void WaitUntil(Predicate done) {
    const ULONGLONG timeout = GetTickCount64() + 6000;
    while (!done()) {
        assert(GetTickCount64() < timeout);
        Sleep(5);
    }
}
}

#define CreateFileW OpenTestIndex
#define GetFileInformationByHandle GetTestIdentity
#include "../../src/mpc-hc/BlurayMediaMonitor.h"
#undef GetFileInformationByHandle
#undef CreateFileW

int main() {
    BlurayMediaMonitor monitor;
    const wchar_t* root = L"R:\\";
    const DWORD mask = BlurayMediaMonitor::DriveMask(root);
    openError = ERROR_FILE_NOT_FOUND;
    assert(!monitor.Start(root) && opens == 1);

    // Establish the baseline even if its first metadata query reports error 87.
    openError = ERROR_SUCCESS;
    infoError = ERROR_INVALID_PARAMETER;
    assert(monitor.Start(root) && opens >= 3);

    auto failedProbe = [&] {
        openError = ERROR_INVALID_PARAMETER;
        const auto before = opens.load();
        monitor.DeviceChange(DBT_DEVICEARRIVAL, mask);
        WaitUntil([&] { return opens.load() >= before + 2; });
        assert(monitor.LossReason() == BlurayMediaMonitor::Present);
    };

    failedProbe();
    auto before = opens.load();
    openError = ERROR_SUCCESS;
    WaitUntil([&] { return opens.load() >= before + 2; });
    assert(monitor.LossReason() == BlurayMediaMonitor::Present);

    failedProbe();
    fileIndex = 2;
    openError = ERROR_SUCCESS;
    WaitUntil([&] { return monitor.LossReason() == BlurayMediaMonitor::Replaced; });
    assert(monitor.Error() == ERROR_SUCCESS);

    assert(monitor.Start(root));
    failedProbe();
    monitor.DeviceChange(DBT_DEVICEREMOVECOMPLETE, mask);
    assert(monitor.LossReason() == BlurayMediaMonitor::Removed);
    monitor.Stop();

    openError = ERROR_SUCCESS;
    assert(monitor.Start(root));
    failedProbe();
    openError = ERROR_ACCESS_DENIED;
    WaitUntil([&] { return monitor.LossReason() == BlurayMediaMonitor::Unavailable; });
    assert(monitor.Error() == ERROR_ACCESS_DENIED);

    openError = ERROR_SUCCESS;
    assert(monitor.Start(root));
    failedProbe();
    WaitUntil([&] { return monitor.LossReason() == BlurayMediaMonitor::Unavailable; });
    assert(monitor.Error() == ERROR_INVALID_PARAMETER);
}
