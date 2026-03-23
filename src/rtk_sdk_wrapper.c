#include <stdint.h>
#include "th_rtk_interface.h"

// Global callback handlers
static void (*global_rtk_callback)(const RTK_LOCATION_RTKData_NMEA*);
static void (*global_spp_callback)(const RTK_LOCATION_SPPData_NMEA*);
static void (*global_rtcm_callback)(const rtcm_t*, const rtcm_t*);
static void (*global_debug_callback)(const char*, int);

// Wrapper functions
void rtk_sdk_init(void) {
    RTK_LOCATION_InitSDKConfig();
}

void rtk_sdk_set_callbacks(
    void (*rtk_callback)(const RTK_LOCATION_RTKData_NMEA*),
    void (*spp_callback)(const RTK_LOCATION_SPPData_NMEA*),
    void (*rtcm_callback)(const rtcm_t*, const rtcm_t*),
    void (*debug_callback)(const char*, int)
) {
    global_rtk_callback = rtk_callback;
    global_spp_callback = spp_callback;
    global_rtcm_callback = rtcm_callback;
    global_debug_callback = debug_callback;
    
    RTK_LOCATION_SetRTKNMEAMsgCallback(rtk_callback);
    RTK_LOCATION_SetSPPNMEAMsgCallback(spp_callback);
    RTK_LOCATION_SetRTCMDataCallback(rtcm_callback);
    RTK_LOCATION_SetDebugCallback(debug_callback);
}

void rtk_sdk_set_debug_level(int level) {
    RTK_LOCATION_SetDebugLevel(level);
}

void rtk_sdk_get_version(char* version, unsigned char* length) {
    RTK_LOCATION_SDKVersion(version, length);
}

void rtk_sdk_handle_rover_data(const uint8_t* data, unsigned int len) {
    RTK_LOCATION_HandleRoverData(data, len);
}

void rtk_sdk_handle_base_data(const uint8_t* data, unsigned int len) {
    RTK_LOCATION_HandleBaseRTCMData(data, len);
}