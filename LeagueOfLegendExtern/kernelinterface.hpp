#pragma once

#include "../IOCTLKernel/communication.h"
#include <winternl.h>
#pragma comment(lib, "ntdll.lib")

extern "C" NTSTATUS NTAPI ZwCreateFile(
	PHANDLE FileHandle,
	ACCESS_MASK DesiredAccess,
	POBJECT_ATTRIBUTES ObjectAttributes,
	PIO_STATUS_BLOCK IoStatusBlock,
	PLARGE_INTEGER AllocationSize,
	ULONG FileAttributes,
	ULONG ShareAccess,
	ULONG CreateDisposition,
	ULONG CreateOptions,
	PVOID EaBuffer,
	ULONG EaLength
);

class KernelInterface
{
public:
	//Handle is a reference to an object
	HANDLE hDriver;

	//LPCSTR is long pointer const string
	KernelInterface(LPCSTR RegistryPath) 
	{
		//Creates or opens a file or I/O device
		//hDriver = CreateFileA(RegistryPath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, 0, 0);

		std::wcout << L"Attempting to open \\Device\\MyDevice with ZwCreateFile\n";

		// 1. 正确初始化 UNICODE_STRING
		UNICODE_STRING deviceName;
		RtlZeroMemory(&deviceName, sizeof(UNICODE_STRING));
		RtlInitUnicodeString(&deviceName, L"\\Device\\MyDevice");

		// 验证长度
		std::wcout << L"Device name length: " << deviceName.Length << L" bytes\n";

		// 2. 正确初始化 OBJECT_ATTRIBUTES
		OBJECT_ATTRIBUTES objAttr;
		RtlZeroMemory(&objAttr, sizeof(OBJECT_ATTRIBUTES));
		objAttr.Length = sizeof(OBJECT_ATTRIBUTES);
		objAttr.RootDirectory = NULL;
		objAttr.ObjectName = &deviceName;
		objAttr.Attributes = OBJ_CASE_INSENSITIVE;  // 移除 OBJ_KERNEL_HANDLE（用户模式不需要）
		objAttr.SecurityDescriptor = NULL;
		objAttr.SecurityQualityOfService = NULL;

		// 3. 准备 IO_STATUS_BLOCK
		IO_STATUS_BLOCK ioStatus;
		RtlZeroMemory(&ioStatus, sizeof(IO_STATUS_BLOCK));

		// 4. 调用 ZwCreateFile（简化参数）
		NTSTATUS status = ZwCreateFile(
			&hDriver,
			GENERIC_READ | GENERIC_WRITE,
			&objAttr,
			&ioStatus,
			NULL,                    // AllocationSize
			FILE_ATTRIBUTE_NORMAL,
			FILE_SHARE_READ | FILE_SHARE_WRITE,
			FILE_OPEN,               // CreateDisposition
			FILE_NON_DIRECTORY_FILE, // CreateOptions（简化）
			NULL,                    // EaBuffer
			0                        // EaLength
		);

		if (NT_SUCCESS(status))
		{
			std::wcout << L"ZwCreateFile succeeded! Handle: " << hDriver << std::endl;
			std::wcout << L"IoStatus Information: " << ioStatus.Information << std::endl;
		}
		else
		{
			std::wcout << L"ZwCreateFile failed: 0x" << std::hex << status << std::endl;
			std::wcout << L"IoStatus Status: 0x" << std::hex << ioStatus.Status << std::endl;
			hDriver = INVALID_HANDLE_VALUE;
		}
	}

	//DWORD is 32-bit unsigned integer.DWORD has a specific range and format Windows functions rely on.
	uintptr_t GetClientAddress(ULONG ProcessID)
	{
		if (hDriver == INVALID_HANDLE_VALUE)
		{
			std::cout << "Invalid handle" << std::endl;
			return 0;
		}

		//ulong is a keyword that is used to declare a variable which can store an unsigned integer
		//ulong keyword occupies 8 bytes (64 bits) space in the memory
		uintptr_t Buffer = { 0 };

		KERNEL_READ_REQUEST ReadRequest;
		ReadRequest.ProcessID = ProcessID;
		ReadRequest.pBuffer = &Buffer;
		ReadRequest.Size = sizeof(uintptr_t);

		//Sends a control code directly to a specified device driver, causing the corresponding device to perform the corresponding operation.
		if (DeviceIoControl(hDriver, IO_GET_CLIENTADDRESS, &ReadRequest, sizeof(ReadRequest), &ReadRequest, sizeof(ReadRequest), 0, 0))
		{
			return Buffer;
		}

		return Buffer;
	}

	template <typename type> 
	type ReadVirtualMemory(ULONG ProcessID, ULONG_PTR ReadAddress, SIZE_T Size) 
	{
		type Buffer = { 0 };

		KERNEL_READ_REQUEST ReadRequest;
		ReadRequest.ProcessID = ProcessID;
		ReadRequest.Address = ReadAddress;
		ReadRequest.pBuffer = &Buffer;
		ReadRequest.Size = Size;

		if (DeviceIoControl(hDriver, IO_READ_REQUEST, &ReadRequest, sizeof(ReadRequest), &ReadRequest, sizeof(ReadRequest), 0, 0))
		{
			return Buffer;
		}
		return Buffer;
	}

	bool ReadVirtualMemoryBuffer(ULONG ProcessID, ULONG_PTR ReadAddress, uint8_t* buffer, SIZE_T Size)
	{
		if (hDriver == INVALID_HANDLE_VALUE || buffer == nullptr || Size == 0)
		{
			return false; // 无效参数
		}

		KERNEL_READ_REQUEST ReadRequest = {};
		ReadRequest.ProcessID = ProcessID;
		ReadRequest.Address = ReadAddress;
		ReadRequest.pBuffer = buffer; // 直接使用传入的缓冲区指针
		ReadRequest.Size = Size;

		DWORD bytesReturned;
		if (DeviceIoControl(hDriver, IO_READ_REQUEST, &ReadRequest, sizeof(ReadRequest), &ReadRequest, sizeof(ReadRequest), &bytesReturned, nullptr))
		{
			return true;
		}
		return false; // 读取失败
	}

	template <typename type>
	bool WriteVirtualMemory(ULONG ProcessID, ULONG_PTR WriteAddress, type writeValue, SIZE_T Size)
	{
		if (hDriver == INVALID_HANDLE_VALUE)
		{
			return false;
		}
		type Buffer = { 0 };

		KERNEL_WRITE_REQUEST WriteRequest;
		WriteRequest.ProcessID = ProcessID;
		WriteRequest.Address = WriteAddress;
		WriteRequest.pBuffer = &writeValue;
		WriteRequest.Size = Size;

		if (DeviceIoControl(hDriver, IO_WRITE_REQUEST, &WriteRequest, sizeof(WriteRequest), &WriteRequest, sizeof(WriteRequest), 0, 0))
		{
			return true;
		}
		return false;
	}
};