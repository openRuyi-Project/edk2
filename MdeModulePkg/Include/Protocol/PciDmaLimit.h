/** @file
  Optional EDK II PCI DMA address limits. Limits are inclusive bus addresses.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#pragma once

#include <Protocol/PciRootBridgeIo.h>

// PCI I/O publishes this read-only policy on a device with a known DMA
// limit. It bounds both AllocateBuffer and Map, including DAC mappings.
typedef struct {
  EFI_PHYSICAL_ADDRESS    MaximumAddress;
} EDKII_PCI_DEVICE_DMA_LIMIT;

// Additional root bridge DMA operations. Pass the standard root bridge I/O
// interface from the same handle. Unmap and FreeBuffer use that interface.
// MaximumAddress must be at least MAX_UINT32. The operation, bridge or
// IOMMU may impose a smaller limit.
typedef struct {
  EFI_STATUS (EFIAPI *Map)(
    IN EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL            *RootBridgeIo,
    IN EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL_OPERATION  Operation,
    IN VOID                                       *HostAddress,
    IN OUT UINTN                                  *NumberOfBytes,
    OUT EFI_PHYSICAL_ADDRESS                      *DeviceAddress,
    OUT VOID                                      **Mapping,
    IN EFI_PHYSICAL_ADDRESS                       MaximumAddress
    );

  EFI_STATUS (EFIAPI *AllocateBuffer)(
    IN EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL  *RootBridgeIo,
    IN EFI_ALLOCATE_TYPE                Type,
    IN EFI_MEMORY_TYPE                  MemoryType,
    IN UINTN                            Pages,
    OUT VOID                            **HostAddress,
    IN UINT64                           Attributes,
    IN EFI_PHYSICAL_ADDRESS             MaximumAddress
    );
} EDKII_PCI_ROOT_BRIDGE_DMA_IO_PROTOCOL;

extern EFI_GUID  gEdkiiPciDeviceDmaLimitProtocolGuid;
extern EFI_GUID  gEdkiiPciRootBridgeDmaIoProtocolGuid;
