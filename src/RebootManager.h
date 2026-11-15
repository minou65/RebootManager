#ifndef REBOOT_MANAGER_H
#define REBOOT_MANAGER_H

#include <Arduino.h>

/**
 * @brief Manages reboot information and history for ESP32 devices.
 */
class RebootManager {
public:
    /**
     * @brief Initializes the RebootManager and records the current reboot.
     *
     * Loads previous reboot information from NVS, increments the reboot counter,
     * updates the crash counter for critical reset reasons, stores the current
     * reset reason, and updates internal state.
     * Should be called once at the start of setup().
     */
    static void begin();

    /**
     * @brief Returns the number of reboots recorded so far.
     *
     * @return Reboot counter value
     */
    static uint32_t getRebootCount();

    /**
     * @brief Returns the number of critical resets recorded so far.
     *
     * @return Crash counter value
     */
    static uint32_t getCrashCount();

    /**
     * @brief Returns the last reboot reason (ESP32 constant).
     *
     * @return Reboot reason constant
     */
    static uint32_t getLastRebootReason();

    /**
     * @brief Returns the reset reason detected during the current boot.
     *
     * @return Current reset reason constant
     */
    static uint32_t getCurrentResetReason();

    /**
     * @brief Returns the reset reason recorded during the previous boot.
     *
     * @return Previous reset reason constant
     */
    static uint32_t getPreviousResetReason();

    /**
     * @brief Converts a reboot reason code to a human-readable string.
     *
     * @param reason The ESP32 reboot reason code
     * @return Human-readable description of the reboot reason
     */
    static String getRebootReasonText(uint32_t reason);

    /**
     * @brief Returns the last reboot reason as a human-readable string.
     *
     * @return Human-readable description of the last reboot reason
     */
    static String getLastRebootReasonText();

    /**
     * @brief Resets the reboot counter to 0.
     */
    static void resetRebootCount();

    /**
     * @brief Clears all stored reboot statistics and reset reasons.
     */
    static void clear();

private:
    static uint32_t _rebootCount;
    static uint32_t _crashCount;
    static uint32_t _currentResetReason;
    static uint32_t _previousResetReason;

    /**
     * @brief Returns whether a reset reason should increment the crash counter.
     */
    static bool isCrashResetReason(uint32_t reason);

    /**
     * @brief Saves current reboot information to NVS.
     */
    static void save();

    /**
     * @brief Loads reboot information from NVS.
     */
    static void load();
};

#endif // REBOOT_MANAGER_H