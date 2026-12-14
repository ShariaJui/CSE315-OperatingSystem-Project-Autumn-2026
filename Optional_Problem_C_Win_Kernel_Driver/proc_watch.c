#include <ntddk.h>

DRIVER_INITIALIZE DriverEntry;
DRIVER_UNLOAD DriverUnload;

VOID ProcessCallback(
    _In_ HANDLE ParentId,
    _In_ HANDLE ProcessId,
    _In_ BOOLEAN Create
) {
    unsigned long long parent_pid = (unsigned long long)(ULONG_PTR)ParentId;
    unsigned long long child_pid  = (unsigned long long)(ULONG_PTR)ProcessId;

    if (Create) {
        DbgPrintEx(
            DPFLTR_IHVDRIVER_ID,
            DPFLTR_INFO_LEVEL,
            "[proc_watch] PROCESS CREATED | ParentPID: %llu -> ChildPID: %llu\n",
            parent_pid,
            child_pid
        );
    } else {
        DbgPrintEx(
            DPFLTR_IHVDRIVER_ID,
            DPFLTR_INFO_LEVEL,
            "[proc_watch] PROCESS EXITED  | ParentPID: %llu -> ChildPID: %llu\n",
            parent_pid,
            child_pid
        );
    }
}

VOID DriverUnload(_In_ PDRIVER_OBJECT DriverObject) {
    UNREFERENCED_PARAMETER(DriverObject);

    /* CRITICAL SAFETY: Unregister process callback before driver memory is freed to prevent BSOD */
    PsSetCreateProcessNotifyRoutine(ProcessCallback, TRUE);

    DbgPrintEx(
        DPFLTR_IHVDRIVER_ID,
        DPFLTR_INFO_LEVEL,
        "[proc_watch] DriverUnload: Callback Unregistered Cleanly.\n"
    );
}

NTSTATUS DriverEntry(
    _In_ PDRIVER_OBJECT DriverObject,
    _In_ PUNICODE_STRING RegistryPath
) {
    UNREFERENCED_PARAMETER(RegistryPath);

    DriverObject->DriverUnload = DriverUnload;

    NTSTATUS status = PsSetCreateProcessNotifyRoutine(ProcessCallback, FALSE);
    if (!NT_SUCCESS(status)) {
        DbgPrintEx(
            DPFLTR_IHVDRIVER_ID,
            DPFLTR_ERROR_LEVEL,
            "[proc_watch] DriverEntry Failed to register callback: 0x%X\n",
            status
        );
        return status;
    }

    DbgPrintEx(
        DPFLTR_IHVDRIVER_ID,
        DPFLTR_INFO_LEVEL,
        "[proc_watch] DriverEntry: Process Watcher Registered.\n"
    );
    return STATUS_SUCCESS;
}