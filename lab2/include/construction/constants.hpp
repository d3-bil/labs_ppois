#pragma once
#include <cstddef>

namespace construction::constants {

// Общие
inline constexpr double kPercentBase = 100.0;
inline constexpr double kHalf = 0.5;
inline constexpr int kDaysPerYear = 365;
inline constexpr double kHoursPerDay = 24.0;
inline constexpr double kDefaultWorkdayHours = 8.0;

// Люди
inline constexpr const char* kDefaultCountry = "Norway";
inline constexpr char kPlusSign = '+';
inline constexpr std::size_t kMinPhoneDigits = 8;
inline constexpr int kAdultAge = 18;
inline constexpr int kVipProjectsCount = 3;
inline constexpr int kMaxBookedDays = 30;
inline constexpr double kStandardMonthlyHours = 160.0;
inline constexpr double kOvertimeMultiplier = 1.5;
inline constexpr double kDefaultBonusRate = 0.1;

// Материалы
inline constexpr double kDefaultSupplierRating = 5.0;
inline constexpr double kMaxRating = 10.0;
inline constexpr double kDefaultMinStockLevel = 10.0;

// Техника
inline constexpr double kMaxEquipmentHours = 1000.0;
inline constexpr double kCraneLiftWearHours = 0.5;
inline constexpr double kBucketCyclesPerHour = 60.0;
inline constexpr double kDefaultRentalPenaltyRate = 0.2;

// Проекты
inline constexpr double kDefaultFloorHeightMeters = 3.0;
inline constexpr int kDefaultMaxFloors = 20;
inline constexpr double kLoadPerCubicMeter = 2.4;
inline constexpr double kConcretePerCubicMeter = 0.3;
inline constexpr double kDefaultContingency = 0.1;
inline constexpr const char* kDefaultCurrency = "NOK";

// Финансы
inline constexpr double kDailyPenaltyRate = 0.001;
inline constexpr double kDefaultVatRate = 0.25;
inline constexpr double kDefaultIncomeTaxRate = 0.22;
inline constexpr double kDefaultSocialRate = 0.141;
inline constexpr double kDefaultPayrollTaxRate = 0.25;
inline constexpr int kDefaultTaxYear = 2026;

// Безопасность и качество
inline constexpr int kSeriousSeverity = 3;
inline constexpr int kMaxSeverity = 5;
inline constexpr double kDefaultQualityThreshold = 70.0;

}  // namespace construction::constants
