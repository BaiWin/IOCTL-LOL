#include <ntifs.h>
#include <wdm.h>
#include "communication.h"
#include "messages.h"
#include "memory.h"

PDEVICE_OBJECT g_pDeviceObject = NULL;
UNICODE_STRING g_symLink;

NTSTATUS UnloadDriver(PDRIVER_OBJECT pDriverObject)
{
	// 删除符号链接
	if (g_symLink.Buffer != NULL)
	{
		IoDeleteSymbolicLink(&g_symLink);
		RtlZeroMemory(&g_symLink, sizeof(UNICODE_STRING));
	}

	// 删除设备对象
	if (g_pDeviceObject != NULL)
	{
		IoDeleteDevice(g_pDeviceObject);
		g_pDeviceObject = NULL;
	}

	//NTSTATUS status = IoDeleteDriver(pDriverObject);

	return STATUS_SUCCESS;
};

NTSTATUS real_main(PDRIVER_OBJECT pDriverObject, PUNICODE_STRING RegistryPath)
{
	UNREFERENCED_PARAMETER(RegistryPath);

	UNICODE_STRING dev_name, sym_link;
	PDEVICE_OBJECT dev_obj;

	RtlInitUnicodeString(&dev_name, L"\\Device\\MyDevice");
	auto status = IoCreateDevice(pDriverObject, 0, &dev_name, FILE_DEVICE_UNKNOWN, FILE_DEVICE_SECURE_OPEN, FALSE, &dev_obj);
	if (status != STATUS_SUCCESS)
	{
		DebugMessage("IoCreateDevice failed: 0x%X\n", status);
		return status;
	}

	RtlInitUnicodeString(&sym_link, L"\\DosDevices\\MyDeviceSymLink");
	status = IoCreateSymbolicLink(&sym_link, &dev_name);
	if (status != STATUS_SUCCESS)
	{
		DebugMessage("IoCreateSymbolicLink failed: 0x%X\n", status);
		IoDeleteDevice(dev_obj);
		return status;
	}

	g_pDeviceObject = dev_obj;
	g_symLink = sym_link;

	/*for (int t = 0; t <= IRP_MJ_MAXIMUM_FUNCTION; t++)
		pDriverObject->MajorFunction[t] = DefaultHandler;*/

	pDriverObject->MajorFunction[IRP_MJ_CREATE] = CreateCall;
	pDriverObject->MajorFunction[IRP_MJ_CLOSE] = CloseCall;
	pDriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = IoControl;
	pDriverObject->DriverUnload = UnloadDriver;
	dev_obj->Flags |= DO_DIRECT_IO;
	dev_obj->Flags &= ~DO_DEVICE_INITIALIZING;

	DebugMessage("Driver loaded successfully!\n");
	return status;
}

NTSTATUS DriverEntry(PDRIVER_OBJECT pDriverObject, PUNICODE_STRING RegistryPath)
{
	UNREFERENCED_PARAMETER(RegistryPath);

	UNICODE_STRING drv_name;
	RtlInitUnicodeString(&drv_name, L"\\Driver\\MyIOCTLDriver13");
	NTSTATUS status = IoCreateDriver(&drv_name, &real_main);
	if (!NT_SUCCESS(status))
	{
		DbgPrint("MyIOCTLDriver: IoCreateDriver failed with status 0x%X\n", status);
		return status;
	}

	if (pDriverObject)
	{
		pDriverObject->DriverUnload = UnloadDriver;
	}

	return STATUS_SUCCESS;
}