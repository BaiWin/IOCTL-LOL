#pragma once
#include <iostream>
#include <Windows.h>
#include <TlHelp32.h>
#include <vector>
#include "kernelinterface.hpp"

extern KernelInterface Driver;

extern uint32_t process_id;
uint32_t get_process_id(const wchar_t* process_name);

template <class T>
T Read(uintptr_t read_address)
{
	return Driver.ReadVirtualMemory<T>((ULONG)process_id, (ULONG_PTR)read_address, sizeof(T));
}

std::unique_ptr<uint8_t[]> ReadBuffer(uintptr_t read_address, size_t data_size);

template<typename S>
bool Write(uintptr_t write_address, const S& value)
{
	return Driver.WriteVirtualMemory<S>((ULONG)process_id, (ULONG_PTR)write_address, value, sizeof(S));
}

static uintptr_t get_module_base_address(const char* module_name)
{
	return Driver.GetClientAddress((ULONG)process_id);
}