//
//  ACPIACAdapter.cpp
//  SMCBatteryManager
//
//  Copyright © 2018 usrsse2. All rights reserved.
//

#include "ACPIACAdapter.hpp"

#include <Headers/kern_util.hpp>

bool ACPIACAdapter::updateStatus() {
	UInt32 acpi = 0;
	bool connected = false;
	if (device->evaluateInteger(AcpiPowerSource, &acpi) == kIOReturnSuccess) {
		DBGLOG("acpic", "return power source %x for %d", acpi, id);
		connected = acpi ? true : false;
	} else {
		// Preserve last known AC state across transient EC/ACPI read failures.
		IOSimpleLockLock(adapterInfoLock);
		connected = adapterInfo->connected;
		IOSimpleLockUnlock(adapterInfoLock);
		DBGLOG("acpic", "failed to query power source for %d, keeping %d", id, connected);
		return connected;
	}

	IOSimpleLockLock(adapterInfoLock);
	adapterInfo->connected = connected;
	IOSimpleLockUnlock(adapterInfoLock);

	return connected;
}
