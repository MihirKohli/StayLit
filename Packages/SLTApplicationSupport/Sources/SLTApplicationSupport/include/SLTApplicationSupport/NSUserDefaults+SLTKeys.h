//
//  NSUserDefaults+SLTKeys.h
//  SLTApplicationSupport
//

#import <Foundation/Foundation.h>
#import <SLTCommon/SLTExport.h>

NS_ASSUME_NONNULL_BEGIN

// User Default Keys
SLT_EXPORT NSString * const SLTUserDefaultsKeyActivateOnLaunch;
SLT_EXPORT NSString * const SLTUserDefaultsKeyAllowDisplaySleep;
SLT_EXPORT NSString * const SLTUserDefaultsKeyKeepAwakeOnLidCloseEnabled;
SLT_EXPORT NSString * const SLTUserDefaultsKeyActivateOnExternalDisplayConnectedEnabled;
SLT_EXPORT NSString * const SLTUserDefaultsKeyDeactivateOnUserSwitchEnabled;
SLT_EXPORT NSString * const SLTUserDefaultsKeyMenuBarIconHighlightDisabled;
SLT_EXPORT NSString * const SLTUserDefaultsKeyMenuBarIconColor;
SLT_EXPORT NSString * const SLTUserDefaultsKeyMenuBarIconPulseDisabled;
SLT_EXPORT NSString * const SLTUserDefaultsKeyMenuBarIconPulseDurationMilliseconds;

/// The default length of one pulse, in seconds.
SLT_EXPORT const NSTimeInterval SLTDefaultMenuBarIconPulseDuration;
/// The shortest and longest pulse the user defaults can ask for, in seconds.
SLT_EXPORT const NSTimeInterval SLTMinimumMenuBarIconPulseDuration;
SLT_EXPORT const NSTimeInterval SLTMaximumMenuBarIconPulseDuration;
SLT_EXPORT NSString * const SLTUserDefaultsKeyIsQuitOnTimerExpirationEnabled;
SLT_EXPORT NSString * const SLTUserDefaultsKeyBatteryCapacityThresholdEnabled;
SLT_EXPORT NSString * const SLTUserDefaultsKeyBatteryCapacityThreshold;
SLT_EXPORT NSString * const SLTUserDefaultsKeyLowPowerModeMonitoringEnabled;
SLT_EXPORT NSString * const SLTUserDefaultsKeyThermalStateMonitoringEnabled;
SLT_EXPORT NSString * const SLTUserDefaultsKeyThermalStateThreshold;

SLT_EXPORT NSString * const SLTUserDefaultsKeyPreReleaseUpdatesEnabled;

/// The color of the menu bar icon.
///
/// The raw values are stored in the user defaults, so do not reorder them.
/// White is 0, so it is the default when nothing is stored.
typedef NS_ENUM(NSInteger, SLTMenuBarIconColor) {
    /// A white icon.
    SLTMenuBarIconColorWhite = 0,
    /// A black icon.
    SLTMenuBarIconColorDark = 1,
    /// A template icon that macOS draws white or black to match the menu bar.
    SLTMenuBarIconColorFollowSystem = 2,
};

/// The lowest battery level a user can pick.
SLT_EXPORT const CGFloat SLTMinimumBatteryCapacityThreshold;

/// Why the Mac must not be kept awake.
typedef NS_ENUM(NSInteger, SLTCutoff)
{
    /// No limit is reached.
    SLTCutoffNone = 0,
    /// The Mac is as hot as the thermal limit or hotter.
    SLTCutoffThermal,
    /// The battery is at the battery limit or lower.
    SLTCutoffBattery,
};

@interface NSUserDefaults (SLTKeys)

/// Returns YES if the sleep wake timer should be activated on app launch.
@property (nonatomic, getter = slt_isActivatedOnLaunch) BOOL slt_activateOnLaunch;

/// Returns YES if the app should allow the display to sleep while still keeping
/// the system awake. This exposes the `caffeinate -i` command.
@property (nonatomic, getter = slt_shouldAllowDisplaySleep) BOOL slt_allowDisplaySleep;

/// Returns YES if the system should stay awake when the MacBook lid is closed.
/// This exposes the `caffeinate -s` command, which only has an effect on AC power.
@property (nonatomic, getter = slt_isKeepAwakeOnLidCloseEnabled) BOOL slt_keepAwakeOnLidCloseEnabled;

/// The color of the menu bar icon. A missing or unknown stored value returns white.
@property (nonatomic) SLTMenuBarIconColor slt_menuBarIconColor;

/// Returns YES if the menu bar icon should not pulse while the sleep wake timer is active.
@property (nonatomic, getter = slt_isMenuBarIconPulseDisabled) BOOL slt_menuBarIconPulseDisabled;

/// The length of one pulse cycle in seconds, from the dimmest screen to the brightest and back.
///
/// The user defaults store whole milliseconds, so the Settings drop-down can bind to them.
/// A missing, non-numeric or non-positive value returns the default of 2 seconds.
/// Any other value is limited to the range of the minimum and maximum duration.
@property (nonatomic) NSTimeInterval slt_menuBarIconPulseDuration;

/// Returns YES if the menu bar icon should not be highlighted on left and right click.
@property (nonatomic, getter = slt_isMenuBarIconHighlightDisabled) BOOL slt_menuBarIconHighlightDisabled;

/// Returns YES if the sleep wake timer should deactivate below a defined battery capacity threshold.
@property (nonatomic, getter = slt_isBatteryCapacityThresholdEnabled) BOOL slt_batteryCapacityThresholdEnabled;

/// A battery capacity threshold in whole percent.
///
/// A value below `SLTMinimumBatteryCapacityThreshold` returns that minimum.
/// A fraction rounds to the nearest whole percent, because the setting takes typed values.
@property (nonatomic) CGFloat slt_batteryCapacityThreshold;

/// Returns YES if the sleep wake timer should deactivate when the Mac gets too hot.
@property (nonatomic, getter=slt_isThermalStateMonitoringEnabled) BOOL slt_thermalStateMonitoringEnabled;

/// The macOS thermal state at which the sleep wake timer deactivates.
///
/// Only fair, serious and critical are valid. Any other stored value returns serious,
/// because nominal would stop every session at once.
@property (nonatomic) NSProcessInfoThermalState slt_thermalStateThreshold;

/// Returns which cut-off setting says the Mac must not be kept awake now.
///
/// The thermal limit wins over the battery limit. The battery limit only counts
/// on battery power, because a low battery on power is charging back up.
/// @param thermalState The current macOS thermal state
/// @param onBattery YES if the Mac runs on a discharging battery
/// @param batteryCapacity The battery level in percent, or a negative value when unknown
- (SLTCutoff)slt_cutoffForThermalState:(NSProcessInfoThermalState)thermalState
                             onBattery:(BOOL)onBattery
                       batteryCapacity:(CGFloat)batteryCapacity;

/// Returns YES if the sleep wake timer should deactivate when Low Power Mode is enabled.
@property (nonatomic, getter=slt_isLowPowerModeMonitoringEnabled) BOOL slt_lowPowerModeMonitoringEnabled;

/// Returns YES if Sparkle should check for pre-release updates.
@property (nonatomic, getter = slt_arePreReleaseUpdatesEnabled) BOOL slt_preReleaseUpdatesEnabled;

/// Returns YES if the app should quit when the sleep wake timer expires.
@property (nonatomic, getter=slt_isQuitOnTimerExpirationEnabled) BOOL slt_quitOnTimerExpirationEnabled;

/// Returns YES if the app should activate when external display is connected.
@property (nonatomic, getter=slt_isActivateOnExternalDisplayConnectedEnabled) BOOL slt_activateOnExternalDisplayConnectedEnabled;

/// Returns YES if the app should deactivate when the user account is switched.
@property (nonatomic, getter=slt_isDeactivateOnUserSwitchEnabled) BOOL slt_deactivateOnUserSwitchEnabled;

@end

NS_ASSUME_NONNULL_END
