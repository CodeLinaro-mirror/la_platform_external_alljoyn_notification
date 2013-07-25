LOCAL_PATH := $(call my-dir)

# the NotificationService.jar library
#==============================================================================

include $(CLEAR_VARS)

LOCAL_MODULE_TAGS := optional

LOCAL_MODULE := NotificationService

LOCAL_SRC_FILES := $(call all-java-files-under, src)

LOCAL_STATIC_JAVA_LIBRARIES := alljoyn \
	about \
	NSCommons

LOCAL_JNI_SHARED_LIBRARIES := liballjoyn_java

include $(BUILD_STATIC_JAVA_LIBRARY)
