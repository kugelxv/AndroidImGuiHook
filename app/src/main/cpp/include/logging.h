#ifndef IL2CPP_LOGGING_H
#define IL2CPP_LOGGING_H

#include <android/log.h>

#define LOG_TAG "ModMenu"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)



#endif //IL2CPP_LOGGING_H
