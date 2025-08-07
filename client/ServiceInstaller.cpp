#include "ServiceInstaller.h"
#include <winsvc.h>

bool ServiceInstaller::InstallService(const std::wstring& serviceName, const std::wstring& displayName, const std::wstring& binaryPath) {
    SC_HANDLE schSCManager = OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if (!schSCManager) return false;

    SC_HANDLE schService = CreateService(
        schSCManager,
        serviceName.c_str(),
        displayName.c_str(),
        SERVICE_ALL_ACCESS,
        SERVICE_WIN32_OWN_PROCESS,
        SERVICE_AUTO_START,
        SERVICE_ERROR_NORMAL,
        binaryPath.c_str(),
        NULL, NULL, NULL, NULL, NULL
    );

    if (schService) {
        CloseServiceHandle(schService);
    }
    CloseServiceHandle(schSCManager);
    return schService != NULL;
}

bool ServiceInstaller::RemoveService(const std::wstring& serviceName) {
    SC_HANDLE schSCManager = OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if (!schSCManager) return false;

    SC_HANDLE schService = OpenService(schSCManager, serviceName.c_str(), SERVICE_ALL_ACCESS);
    if (!schService) {
        CloseServiceHandle(schSCManager);
        return false;
    }

    bool result = DeleteService(schService);
    CloseServiceHandle(schService);
    CloseServiceHandle(schSCManager);
    return result;
}

bool ServiceInstaller::StartService(const std::wstring& serviceName) {
    SC_HANDLE schSCManager = OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if (!schSCManager) return false;

    SC_HANDLE schService = OpenService(schSCManager, serviceName.c_str(), SERVICE_START);
    if (!schService) {
        CloseServiceHandle(schSCManager);
        return false;
    }

    bool result = ::StartService(schService, 0, NULL);
    CloseServiceHandle(schService);
    CloseServiceHandle(schSCManager);
    return result;
}

bool ServiceInstaller::StopService(const std::wstring& serviceName) {
    SC_HANDLE schSCManager = OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if (!schSCManager) return false;

    SC_HANDLE schService = OpenService(schSCManager, serviceName.c_str(), SERVICE_STOP);
    if (!schService) {
        CloseServiceHandle(schSCManager);
        return false;
    }

    SERVICE_STATUS status;
    bool result = ControlService(schService, SERVICE_CONTROL_STOP, &status);
    CloseServiceHandle(schService);
    CloseServiceHandle(schSCManager);
    return result;
}