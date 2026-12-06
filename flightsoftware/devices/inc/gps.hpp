// #pragma once

// #include "bus_handler.hpp"
// #include "ibus.hpp"
// #include "idevice.hpp"

// // enum class GNSSFixType : uint8_t {
// //     kNoFix = 0,
// //     kDeadReckoning = 1,
// //     k2DFix = 2,
// //     k3DFix = 3,
// //     kGNSS_AND_DeadReckoning = 4,
// //     kTimeFixOnly = 5
// // };

// // struct GNSSFixData {
// //     GNSSFixType fix_type;

// //     bool gnssFixOk;     // 1 = valid fix (i.e within DOP & accuracy masks)
// //     bool diffSoln;      // 1 = differential corrections were applied
// //     bool headVehValid;  // 1 = heading of vehicle is valid, only set if
// the
// //                         // receiver is in sensor fusion mode

// //     enum class PowerModeState : uint8_t {
// //         kPSMNotActive = 0,
// //         kEnabled = 1,
// //         kAcquisition = 2,
// //         kTracking = 3,
// //         kPowerOptimizedTracking = 4,
// //         kInactive = 5
// //     };

// //     enum class CarrierPhaseRangeSolution : uint8_t {
// //         kNoSolution = 0,
// //         kWithFloatingAmbiguities = 1,
// //         kWithFixedAmbiguities = 2
// //     };

// //     PowerModeState psmState;
// //     CarrierPhaseRangeSolution carrSoln;
// // };

// // struct GNSSTimeData {
// //     uint32_t iTOW;
// //     uint16_t year;
// //     uint8_t month;
// //     uint8_t day;
// //     uint8_t hour;
// //     uint8_t min;
// //     uint8_t sec;

// //     uint32_t tAcc;
// //     int32_t nano;

// //     bool valid_date;
// //     bool valid_time;
// //     bool fully_resolved;
// // };

// // struct GNSSPositionData {
// //     uint8_t numSatellites;

// //     float longitude_deg;
// //     float latitude_deg;

// //     uint32_t height_mm;
// //     uint32_t hMSL_mm;
// //     uint32_t h_accuracy_mm;
// //     uint32_t v_accuracy_mm;

// //     int32_t vel_north_mm;
// //     int32_t vel_east_mm;
// //     int32_t vel_down_mm;

// //     int32_t ground_speed;
// //     float heading_of_motion;
// //     uint32_t speed_accuracy_mm;
// //     float heading_accuracy;

// //     float p_dop;
// // }

// struct GPSData {
//     uint32_t iTOW;  // ms - GPS time of week of the navigation epoch.
//     uint16_t year;  // y - Year (UTC)
//     uint8_t month;  // month - Month, range 1..12 (UTC)
//     uint8_t day;    // d - Day of month, range 1..31 (UTC)
//     uint8_t hour;   // h - Hour of day, range 0..23 (UTC)
//     uint8_t min;    // min - Minute of hour, range 0..59 (UTC)
//     uint8_t sec;    // s - Seconds of minute, range 0..60 (UTC)
//     uint8_t valid;  // Validity flags
//     // bit 0 - U:1 validDate - - 1 = valid UTC Date (see section Time
//     validity
//     // in the integration manual for details)
//     // bit 1 - U:1 validTime - - 1 =
//     // valid UTC time of day (see section Time validity in the integration
//     // manual for details)
//     // bit 2 - U:1 fullyResolved - - 1 = UTC time of day has
//     // been fully resolved (no seconds uncertainty). Cannot be used to check
//     if
//     // time is completely solved.
//     // bit 3 - U:1 validMag - - 1 = valid magnetic
//     // declination
//     uint32_t tAcc;    // ns - Time accuracy estimate (UTC)
//     int32_t nano;     // ns - Fraction of second, range -1e9 .. 1e9 (UTC)
//     uint8_t fixType;  // GNSSfix Type:
//                       // • 0 = no fix
//                       // • 1 = dead reckoning only
//                       // • 2 = 2D-fix
//                       // • 3 = 3D-fix
//                       // • 4 = GNSS + dead reckoning combined
//                       // • 5 = time only fix
//     uint8_t flags;    // Fix status flags
//     // bit 0   U:1 gnssFixOK - - 1 = valid fix (i.e within DOP & accuracy
//     masks)
//     // bit 1   U:1 diffSoln - - 1 = differential corrections were applied
//     // bits 4…2   U:3 psmState - - Power save mode state (see Power
//     management
//     // section in the integration manual for details
//     // • 0 = PSM is not active
//     // • 1 = Enabled (an intermediate state before
//     // Acquisition state
//     // • 2 = Acquisition
//     // • 3 = Tracking
//     // • 4 = Power Optimized Tracking
//     // • 5 = Inactive
//     // bit 5   U:1 headVehValid - - 1 = heading of vehicle is valid, only set
//     if
//     // the receiver is in sensor fusion mode
//     // bits 7…6   U:2 carrSoln - - Carrier
//     // phase range solution status:
//     // • 0 = no carrier phase range solution
//     // • 1 = carrier phase range solution with floating ambiguities
//     // • 2 = carrier phase range solution with fixed ambiguities
//     // (not supported for protocol versions less than 20.00)
//     uint8_t flags2;  // Additional flags
//     // bit 5   U:1 confirmedAvai - - 1 = information about UTC Date and Time
//     of
//     // Day validity confirmation is available (see section Time validity in
//     the
//     // integration manual for details) This flag is only supported in
//     Protocol
//     // Versions 19.00, 19.10, 20.10, 20.20, 20.30, 22.00, 23.00, 23.01, 27
//     and
//     // 28.
//     // bit 6   U:1 confirmedDate - - 1 = UTC Date validity could be confirmed
//     // (see section Time validity in the integration manual for details)
//     // bit 7   U:1 confirmedTime - - 1 = UTC Time of Day could be confirmed
//     (see
//     // section Time validity in the integration manual for details)
//     uint8_t numSV;   // Number of satellites used in Nav Solution
//     float lon;       // deg - Longitude
//     float lat;       // deg - Latitude
//     int32_t height;  // mm - Height above ellipsoid
//     int32_t hMSL;    // mm - Height above mean sea level
//     uint32_t hAcc;   // mm - Horizontal accuracy estimate
//     uint32_t vAcc;   // mm - Vertical accuracy estimate
//     int32_t velN;    // mm/s - NED north velocity
//     int32_t velE;    // mm/s - NED east velocity
//     int32_t velD;    // mm/s - NED down velocity
//     int32_t gSpeed;  // mm/s - Ground Speed (2-D)
//     float headMot;   // deg - Heading of motion (2-D)
//     uint32_t sAcc;   // mm/s - Speed accuracy estimate
//     float headAcc;  // deg - Heading accuracy estimate (both motion and
//     vehicle) float pDOP;     // Position DOP uint16_t flags3;  // Additional
//     flags
//     // bit 0   U:1 invalidLlh - - 1 = Invalid lon, lat, height and hMSL
//     // bits 4…1   U:4 lastCorrection
//     // Age
//     // - - Age of the most recently received differential
//     // correction:
//     // • 0 = Not available
//     // • 1 = Age between 0 and 1 second
//     // • 2 = Age between 1 (inclusive) and 2 seconds
//     // • 3 = Age between 2 (inclusive) and 5 seconds
//     // • 4 = Age between 5(inclusive) and 10 seconds
//     // • 5 = Age between 10(inclusive) and 15 seconds
//     // • 6 = Age between 15(inclusive) and 20 seconds
//     // • 7 = Age between 20(inclusive) and 30 seconds
//     // • 8 = Age between 30(inclusive) and 45 seconds
//     // • 9 = Age between 45(inclusive) and 60 seconds
//     // • 10 = Age between 60(inclusive) and 90 seconds
//     // • 11 = Age between 90(inclusive) and 120 seconds
//     // • >= 12 = Age greater or
//     //            equal than 120 seconds bit 13 U : 1 authTime -
//     //                -Flag that indicates if the output time has been
//     validated
//     //                    against an external trusted time source
//     // • 0 = Time is not authenticated
//     // • 1 = Time is authenticated
//     float headVeh;  // deg - Heading of vehicle (2-D), this is only valid
//     when
//                     // headVehValid is set, otherwise the output is set to
//                     the
//                     // heading of motion

//     float magDec;  // deg - Magnetic declination. Only supported in ADR 4.10
//                    // and later.

//     float magAcc;  // deg - Magnetic declination accuracy. Only supported in
//                    // ADR 4.10 and later.
// };

// enum class GPSCommDataType : uint8_t { kGetBytes = 0, kRead = 1 };

// class GPS : public IDevice {
//    public:
//     GPS(IBus* bus);

//     DeviceStatus initialize();

//     // bool read();
//     void getReadRequest(I2CBusRequest& request);
//     void getBytesAvailableRequest(I2CBusRequest& request);

//     bool parseData(GPSData& gps_data);

//     uint16_t getLastAvailableBytes() {
//         return (static_cast<uint16_t>(rx_available_bytes_[1]) << 8) |
//                rx_available_bytes_[0];
//     }

//     void clearLastAvailableBytes() {
//         rx_available_bytes_[0] = 0;
//         rx_available_bytes_[1] = 0;
//     }

//    private:
//     IBus* bus_;

//     constexpr static I2CDeviceID dev_id_ = I2CDeviceID::kGPS;

//     constexpr static uint8_t kDeviceAddress = 0x42
//                                               << 1;  // Shifted 1 bit for HAL

//     constexpr static uint8_t kRegisterNumBytesAvailableHigh_ = 0xFD;

//     // UBX
//     constexpr static uint8_t kUBXHeader_[2] = {0xb5, 0x62};
//     constexpr static uint8_t kUBX_NAV_PVT_Class_ = 0x01;
//     constexpr static uint8_t kUBX_NAV_PVT_ID_ = 0x07;
//     constexpr static uint8_t kUBX_NAV_PVT_Payload_Start_ = 0x06;

//     uint8_t tx_buffer_[2] = {kDeviceAddress, 0xFF};
//     uint8_t rx_buffer_[1024] = {};

//     uint8_t rx_available_bytes_[2];
// };