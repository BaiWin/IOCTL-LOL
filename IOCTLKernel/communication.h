#pragma once

#define IO_GET_CLIENTADDRESS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x666, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define IO_READ_REQUEST CTL_CODE(FILE_DEVICE_UNKNOWN, 0x667, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define IO_WRITE_REQUEST CTL_CODE(FILE_DEVICE_UNKNOWN, 0x668, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define IO_REQUEST_PROCESSID CTL_CODE(FILE_DEVICE_UNKNOWN, 0x669, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)




#ifdef _KERNEL_MODE
// 内核模式包含
#include <ntifs.h>
#include <wdm.h>

// 定义用户态也需要的类型（如果内核已经定义了就不需要重复）
typedef ULONG_PTR SIZE_T;

NTSTATUS IoControl(PDEVICE_OBJECT DeviceObject, PIRP irp);

NTSTATUS CloseCall(PDEVICE_OBJECT DeviceObject, PIRP irp);

NTSTATUS CreateCall(PDEVICE_OBJECT DeviceObject, PIRP irp);

NTSTATUS DefaultHandler(PDEVICE_OBJECT DeviceObject, PIRP Irp);

#else
// 用户模式包含
#include <windows.h>
#include <winnt.h>

// 确保有必要的类型定义
typedef unsigned long ULONG;
typedef unsigned char UCHAR;
typedef unsigned long long ULONG_PTR;
typedef void* PVOID;
typedef long LONG;

#endif


typedef struct _KERNEL_READ_REQUEST
{
	ULONG ProcessID;
	ULONG_PTR Address;
	PVOID pBuffer;
	ULONG Size;
} KERNEL_READ_REQUEST, * PKERNEL_READ_REQUEST;

typedef struct _KERNEL_WRITE_REQUEST
{
	ULONG ProcessID;
	ULONG_PTR Address;
	PVOID pBuffer;
	ULONG Size;
} KERNEL_WRITE_REQUEST, * PKERNEL_WRITE_REQUEST;