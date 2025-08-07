#ifndef SERVICE_INSTALLER_H
#define SERVICE_INSTALLER_H

#include <windows.h>
#include <string>

class ServiceInstaller {
public:
    static bool InstallService(const std::wstring& serviceName, const std::wstring& displayName, const std::wstring& binaryPath);
    static bool RemoveService(const std::wstring& serviceName);
    static bool StartService(const std::wstring& serviceName);
    static bool StopService(const std::wstring& serviceName);
};

#endif