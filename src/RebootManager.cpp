#include "RebootManager.h"
#include <Preferences.h>
#include <esp_system.h>

// Definition of static member variables
uint32_t RebootManager::_rebootCount = 0;
uint32_t RebootManager::_crashCount = 0;
uint32_t RebootManager::_currentResetReason = 0;
uint32_t RebootManager::_previousResetReason = 0;

void RebootManager::begin() {
    load();

    esp_reset_reason_t reason_ = esp_reset_reason();

    // Increment reboot count
    _rebootCount++;
    if (isCrashResetReason((uint32_t)reason_)) {
        _crashCount++;
    }
    _previousResetReason = _currentResetReason;
    _currentResetReason = (uint32_t)reason_;
    save();
}

void RebootManager::save() {
    Preferences prefs_;
    if (!prefs_.begin("RebootManager", false)) {
        return;
    }

    prefs_.putUInt("reboots", _rebootCount);
    prefs_.putUInt("crashes", _crashCount);
    prefs_.putUInt("last_reason", _currentResetReason);
    prefs_.putUInt("previous_reason", _previousResetReason);
    prefs_.end();
}

void RebootManager::load() {
    Preferences prefs_;
    if (!prefs_.begin("RebootManager", true)) {
        _rebootCount = 0;
        _crashCount = 0;
        _currentResetReason = 0;
        _previousResetReason = 0;
        return;
    }
    _rebootCount = prefs_.getUInt("reboots", 0);
    _crashCount = prefs_.getUInt("crashes", 0);
    _currentResetReason = prefs_.getUInt("last_reason", 0);
    _previousResetReason = prefs_.getUInt("previous_reason", 0);
    prefs_.end();
}

uint32_t RebootManager::getRebootCount() {
    return _rebootCount;
}

uint32_t RebootManager::getCrashCount() {
    return _crashCount;
}

uint32_t RebootManager::getLastRebootReason() {
    return getCurrentResetReason();
}

uint32_t RebootManager::getCurrentResetReason() {
    return _currentResetReason;
}

uint32_t RebootManager::getPreviousResetReason() {
    return _previousResetReason;
}

bool RebootManager::isCrashResetReason(uint32_t reason) {
    switch (reason) {
    case ESP_RST_PANIC:
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT:
    case ESP_RST_BROWNOUT:
    case ESP_RST_CPU_LOCKUP:
        return true;
    default:
        return false;
    }
}

String RebootManager::getRebootReasonText(uint32_t reason) {
    switch (reason) {
    case ESP_RST_UNKNOWN:    return "Unknown";
    case ESP_RST_POWERON:    return "Power on";
    case ESP_RST_EXT:        return "External reset";
    case ESP_RST_SW:         return "Software reset";
    case ESP_RST_PANIC:      return "Panic reset";
    case ESP_RST_INT_WDT:    return "Interrupt watchdog reset";
    case ESP_RST_TASK_WDT:   return "Task watchdog reset";
    case ESP_RST_WDT:        return "Other watchdog reset";
    case ESP_RST_DEEPSLEEP:  return "Deep sleep reset";
    case ESP_RST_BROWNOUT:   return "Brownout reset";
    case ESP_RST_SDIO:       return "SDIO reset";
    case ESP_RST_USB:        return "USB reset";
    case ESP_RST_JTAG:       return "JTAG reset";
    case ESP_RST_EFUSE:      return "EFUSE reset";
    case ESP_RST_PWR_GLITCH: return "Power glitch reset";
    case ESP_RST_CPU_LOCKUP: return "CPU lockup reset";
    default:                 return "Unknown reason code: " + String(reason);
    }
}

String RebootManager::getLastRebootReasonText() {
    return getRebootReasonText(_currentResetReason);
}

void RebootManager::resetRebootCount() {
    _rebootCount = 0;
    save();
}

void RebootManager::clear() {
    _rebootCount = 0;
    _crashCount = 0;
    _currentResetReason = 0;
    _previousResetReason = 0;
    save();
}