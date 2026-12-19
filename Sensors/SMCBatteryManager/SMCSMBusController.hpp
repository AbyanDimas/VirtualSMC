//
//  SMCSMBusController.hpp
//  SMCBatteryManager
//
//  Copyright © 2018 usrsse2. All rights reserved.
//

#ifndef SMCSMBusController_hpp
#define SMCSMBusController_hpp

#include <Headers/kern_util.hpp>
#include <IOKit/IOService.h>
#include <IOKit/IOSMBusController.h>
#include <IOKit/battery/AppleSmartBatteryCommands.h>
#include "BatteryManager.hpp"

class EXPORT SMCSMBusController : public IOSMBusController {
	OSDeclareDefaultStructors(SMCSMBusController)

	/**
	 *  This is here to avoid collisions in case of future expansion of IOSMBusController class.
	 *  WARNING! It is important that this is the first member of the class!
	 */
	void *reserved[8] {};

	/**
	 *  Supported power states
	 */
	IOPMPowerState smbusPowerStates[2] {
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{1, kIOPMPowerOn, kIOPMPowerOn, kIOPMPowerOn, 0, 0, 0, 0, 0, 0, 0, 0}
	};

	/**
	 Set received data for a transaction to a 16-bit integer value

	 @param transaction SMBus transaction
	 @param valueToWrite Value to write
	 */
	static void setReceiveData(IOSMBusTransaction *transaction, uint16_t valueToWrite);

	/**
	 *  Watchdog interval and fast per-request completion delay in milliseconds.
	 */
	static constexpr uint32_t TimerTimeoutMs = 50;
	static constexpr uint32_t FastRequestDelayMs = 4;

	/**
	 *  Minimum interval between unchanged ACPI alarm forwards to AppleSmartBatteryManager.
	 */
	static constexpr uint64_t AlarmDebounceNs = 10000000000ULL;

	/**
	 *  A workloop in charge of handling timer events with requests.
	 */
	IOWorkLoop *workLoop {nullptr};

	/**
	 *  Timer event source for processing requests.
	 */
	IOTimerEventSource *timer {nullptr};

	/**
	 *  Registered SMBus requests.
	 */
	OSArray *requestQueue {nullptr};

	/**
	 *  Create battery date in AppleSmartBattery format
	 *
	 *  @param day     manufacturing date
	 *  @param month   manufacturing month
	 *  @param year    manufacturing year
	 *
	 *  @return date in AppleSmartBattery format
	 */
	static constexpr uint16_t makeBatteryDate(uint16_t day, uint16_t month, uint16_t year) {
		return (day & 0x1FU) | ((month & 0xFU) << 5U) | (((year - 1980U) & 0x7FU) << 9U);
	}

public:
	/**
	 *  Perform initialisation.
	 *
	 *  @param properties  matching properties.
	 *
	 *  @return true on success.
	 */
	bool init(OSDictionary *properties) override;

	/**
	 *  Decide on target compatibility.
	 *
	 *  @param provider  parent IOService object
	 *  @param score     probing score
	 *
	 *  @return self if we could load anyhow.
	 */
	IOService *probe(IOService *provider, SInt32 *score) override;
	
	/**
	 *  Start the driver by setting up the workloop and preparing the matching.
	 *
	 *  @param provider  parent IOService object
	 *
	 *  @return true on success
	 */
	bool start(IOService *provider) override;
	
	/**
	 *  Dummy unload of the driver (currently no-op!).
	 *
	 *  @param provider  parent IOService object
	 */
	void stop(IOService *provider) override;

	/**
	 *  Handle external notification from ACPI battery instance
	 *
	 *  @param target  SMCSMBusController instance
	 *
	 *  @return kIOReturnSuccess
	 */
	static IOReturn handleACPINotification(void *target);
	
	/**
	 *  Handle notification about going to sleep or waking up
	 *
	 *  @param state   Power state (0 - sleep, 1 - wake)
	 *  @param device  SMCBatteryManager
	 *  @return kIOPMAckImplied
	 */
	IOReturn setPowerState(unsigned long state, IOService * device) override;
	
protected:
	/**
	 *  Returns the current work loop.
	 *  We should properly override this, as our provider has no work loop.
	 *
	 *  @return current workloop for request handling.
	 */
	IOWorkLoop *getWorkLoop() const override {
		return workLoop;
	}

	/**
	 *  Request handling routine used for handling battery commands.
	 *
	 *  @param request request to handle
	 *
	 *  @return request handling result.
	 */
	IOSMBusStatus startRequest(IOSMBusRequest *request) override;

	/**
	 *  Timer event used to handled queued AppleSmartBatteryManager SMBus requests.
	 */
	void handleBatteryCommandsEvent();
	
	/**
	 *  Holds value of batteriesConnected() when the previous notification was sent, must be guarded by stateLock
	 *
	 *  @return true on success
	 */
	bool prevBatteriesConnected {false};

	/**
	 *  Holds value of adaptersConnected() when the previous notification was sent, must be guarded by stateLock
	 *
	 *  @return true on success
	 */
	bool prevAdaptersConnected {false};

	/**
	 *  Last battery charging state and alarm timestamp (guarded by stateLock).
	 */
	uint32_t prevChargingState {0};
	uint64_t lastAlarmNs {0};
};

#endif /* SMCSMBusController_hpp */
