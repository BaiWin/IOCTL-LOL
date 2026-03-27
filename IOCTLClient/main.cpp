#include <iostream>
#include "memory.h"

int main()
{
	//KernelInterface Driver = KernelInterface("\\\\.\\Null");   //\\\\.\\MyDeviceSymLink

	process_id = get_process_id(L"League of Legends.exe");

	std::cout << "ProcessID" << process_id << std::endl;

	while (true)
	{
		uintptr_t baseAddress = Driver.GetClientAddress(process_id);
		std::cout << "ClientAddress" << std::hex << baseAddress << std::endl;
		int v1 = Read<int>(baseAddress + 0x5040);
		std::cout << "v1 : " << std::dec << v1 << std::endl;
		/*Write<int>(baseAddress + 0x5040, 500);

		ULONG data_size = 64;

		auto buffer = ReadBuffer(baseAddress + 0x5050, data_size);

		float viewMatrix4x4[16] = { 0 };

		if (buffer)
		{
			std::memcpy(viewMatrix4x4, buffer.get(), data_size);
			for (int i = 0; i < 16; ++i)
			{
				std::cout << "," << viewMatrix4x4[i];
			}
		}*/
		

		Sleep(1000);
	}
}