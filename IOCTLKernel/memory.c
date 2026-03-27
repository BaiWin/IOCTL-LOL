#include "memory.h"
#include "messages.h"

NTSTATUS KernelReadVirtualMemory(PEPROCESS Process, PVOID SourceAddress, PVOID TargetAddress, SIZE_T Size)
{
	SIZE_T Bytes;

	return MmCopyVirtualMemory(Process, SourceAddress, PsGetCurrentProcess(), TargetAddress, Size, KernelMode, &Bytes);
}

NTSTATUS KernelWriteVirtualMemory(PEPROCESS Process, PVOID SourceAddress, PVOID TargetAddress, SIZE_T Size)
{
	SIZE_T Bytes;

	return MmCopyVirtualMemory(PsGetCurrentProcess(), SourceAddress, Process, TargetAddress, Size, KernelMode, &Bytes);
}

NTSTATUS KernelGetModuleBase(PEPROCESS Process, PVOID TargetAddress, SIZE_T Size)
{
	SIZE_T Bytes;

	PVOID SourceAddress = PsGetProcessSectionBaseAddress(Process);

	return MmCopyVirtualMemory(Process, &SourceAddress, PsGetCurrentProcess(), TargetAddress, Size, KernelMode, &Bytes);
}
