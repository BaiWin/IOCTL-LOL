#pragma warning (disable : 4022)
#include "communication.h"
#include "messages.h"
#include "memory.h"

//The IRP structure is a partially opaque structure that represents an I/O request packet.
NTSTATUS IoControl(PDEVICE_OBJECT DeviceObject, PIRP irp)
{
	UNREFERENCED_PARAMETER(DeviceObject);
	NTSTATUS Status = STATUS_UNSUCCESSFUL;
	ULONG ByteIO = 0;

	//The IO_STACK_LOCATION structure defines an I/O stack location, 
	//which is an entry in the I/O stack that is associated with each IRP. 
	//Each I/O stack location in an IRP has some common members and some request-type-specific members.
	PIO_STACK_LOCATION stack = IoGetCurrentIrpStackLocation(irp);

	ULONG ControlCode = stack->Parameters.DeviceIoControl.IoControlCode;

	if (ControlCode == IO_GET_CLIENTADDRESS)
	{
		PKERNEL_READ_REQUEST ReadInput = (PKERNEL_READ_REQUEST)irp->AssociatedIrp.SystemBuffer;
		PEPROCESS Process = NULL;

		if (NT_SUCCESS(PsLookupProcessByProcessId((HANDLE)ReadInput->ProcessID, &Process)))
		{
			if (PsGetProcessExitStatus(Process) != STATUS_PENDING)
			{
				ObDereferenceObject(Process);
				ByteIO = sizeof(KERNEL_READ_REQUEST);
				Status = STATUS_UNSUCCESSFUL;
				goto CompleteRequest;
			}
			Status = KernelGetModuleBase(Process, ReadInput->pBuffer, ReadInput->Size);
			ByteIO = sizeof(KERNEL_READ_REQUEST);

			ObDereferenceObject(Process);
		}
	}
	else if (ControlCode == IO_READ_REQUEST)
	{
		PKERNEL_READ_REQUEST ReadInput = (PKERNEL_READ_REQUEST)irp->AssociatedIrp.SystemBuffer;
		PEPROCESS Process = NULL;
		
		if (NT_SUCCESS(PsLookupProcessByProcessId(ReadInput->ProcessID, &Process)))
		{
			if (PsGetProcessExitStatus(Process) != STATUS_PENDING || ReadInput->Address > MM_USER_PROBE_ADDRESS)
			{
				ObDereferenceObject(Process);
				ByteIO = sizeof(KERNEL_READ_REQUEST);
				Status = STATUS_UNSUCCESSFUL;
				goto CompleteRequest;
			}
			Status = KernelReadVirtualMemory(Process, ReadInput->Address, ReadInput->pBuffer, ReadInput->Size);
			ByteIO = sizeof(KERNEL_READ_REQUEST);

			ObDereferenceObject(Process);
		}
	}
	else if (ControlCode == IO_WRITE_REQUEST)
	{
		PKERNEL_WRITE_REQUEST WriteInput = (PKERNEL_WRITE_REQUEST)irp->AssociatedIrp.SystemBuffer;
		PEPROCESS Process = NULL;

		if (NT_SUCCESS(PsLookupProcessByProcessId(WriteInput->ProcessID, &Process)))
		{
			if (PsGetProcessExitStatus(Process) != STATUS_PENDING || WriteInput->Address > MM_USER_PROBE_ADDRESS)
			{
				ObDereferenceObject(Process);
				ByteIO = sizeof(KERNEL_READ_REQUEST);
				Status = STATUS_UNSUCCESSFUL;
				goto CompleteRequest;
			}
			Status = KernelWriteVirtualMemory(Process, WriteInput->pBuffer, WriteInput->Address, WriteInput->Size);
			ByteIO = sizeof(KERNEL_READ_REQUEST);

			ObDereferenceObject(Process);
		}
	}
	else if (ControlCode == IO_REQUEST_PROCESSID) 
	{
		/*PULONG OutPut = (PULONG)irp->AssociatedIrp.SystemBuffer;
		*OutPut = ProcessID;
		DebugMessage("ProcessID requested!\n");*/
	}
	else
	{
		ByteIO = 0;
	}

CompleteRequest:
	irp->IoStatus.Status = Status;
	irp->IoStatus.Information = ByteIO;
	IoCompleteRequest(irp, IO_NO_INCREMENT);

	return Status;
}

NTSTATUS CloseCall(PDEVICE_OBJECT DeviceObject, PIRP irp)
{
	UNREFERENCED_PARAMETER(DeviceObject);
	irp->IoStatus.Status = STATUS_SUCCESS;
	irp->IoStatus.Information = 0;

	IoCompleteRequest(irp, IO_NO_INCREMENT);

	DebugMessage("Connection terminated!\n");

	return STATUS_SUCCESS;
}

NTSTATUS CreateCall(PDEVICE_OBJECT DeviceObject, PIRP irp)
{
	UNREFERENCED_PARAMETER(DeviceObject);
	irp->IoStatus.Status = STATUS_SUCCESS;
	irp->IoStatus.Information = 0;

	IoCompleteRequest(irp, IO_NO_INCREMENT);

	DebugMessage("CreateCall was called, connection established!\n");

	return STATUS_SUCCESS;
}

NTSTATUS DefaultHandler(PDEVICE_OBJECT DeviceObject, PIRP Irp)
{
	UNREFERENCED_PARAMETER(DeviceObject);

	Irp->IoStatus.Status = STATUS_NOT_SUPPORTED;
	Irp->IoStatus.Information = 0;

	IoCompleteRequest(Irp, IO_NO_INCREMENT);

	return STATUS_NOT_SUPPORTED;
}