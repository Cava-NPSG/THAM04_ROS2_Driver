#ifndef RTK_SDK_WRAPPER_H
#define RTK_SDK_WRAPPER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void rtk_sdk_init(void);

void rtk_sdk_set_callbacks(
    void (*rtk_callback)(const void*),
    void (*spp_callback)(const void*),
    void (*rtcm_callback)(const void*, const void*),
    void (*debug_callback)(const char*, int)
);

void rtk_sdk_set_debug_level(int level);

void rtk_sdk_get_version(char* version, unsigned char* length);

void rtk_sdk_handle_rover_data(const uint8_t* data, unsigned int len);

void rtk_sdk_handle_base_data(const uint8_t* data, unsigned int len);

#ifdef __cplusplus
}
#endif

#endif // RTK_SDK_WRAPPER_H