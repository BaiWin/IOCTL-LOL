#include "memory.h"
#include "kernelinterface.hpp"

KernelInterface Driver = KernelInterface("\\\\.\\MyDeviceSymLink");

uint32_t process_id;

struct HandleDisposer
{
	using pointer = HANDLE;
	void operator()(HANDLE handle) const
	{
		if (handle != nullptr && handle != INVALID_HANDLE_VALUE)
		{
			CloseHandle(handle);
		}
	}
};

uint32_t get_process_id(const wchar_t* processName)
{
	uint32_t PID = 0;
	HANDLE hProcessSnapshot;
	PROCESSENTRY32 PE32;

	// Take a snapshot of all processes in the system.
	hProcessSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);
	if (hProcessSnapshot == INVALID_HANDLE_VALUE)
	{
		std::cout << "<CreateToolhelp32Snapshot> Invalid handle";
		return 0;
	}

	// Set the size of the structure before using it.
	PE32.dwSize = sizeof(PROCESSENTRY32);

	// Retrieves information about the first process and exit if unsuccessful
	if (!Process32First(hProcessSnapshot, &PE32))
	{
		std::cout << "<Process32First> Error " << GetLastError() << '\n';
		CloseHandle(hProcessSnapshot);
		return 0;
	}

	// Now walk the snapshot of processes,
	// and find the right process then get its PID
	do
	{
		// Returns 0 value indicates that both wchar_t* string are equal
		if (wcscmp(processName, PE32.szExeFile) == 0)
		{
			PID = PE32.th32ProcessID;
			break;
		}
	} while (Process32Next(hProcessSnapshot, &PE32));

	CloseHandle(hProcessSnapshot);
	return PID;
}

std::unique_ptr<uint8_t[]> ReadBuffer(uintptr_t read_address, size_t data_size)
{
	if (data_size == 0)
	{
		return nullptr; // 返回空指针表示无效大小
	}

	// 使用 unique_ptr 管理动态分配的字节数组
	auto buffer = std::make_unique<uint8_t[]>(data_size);
	bool success = Driver.ReadVirtualMemoryBuffer((ULONG)process_id, (ULONG_PTR)read_address, buffer.get(), data_size);
	if (!success)
	{
		return nullptr; // 返回空指针表示失败
	}
	return buffer;
}