lLOCAL_PATH := $(call my-dir)

# the NSNativePlatformAndr.jar
#==============================================================================

include $(CLEAR_VARS)

LOCAL_MODULE_TAGS := optional

LOCAL_MODULE := NSNativePlatformAndr

LOCAL_SRC_FILES := $(call all-java-files-under, src)
LOCAL_RESOURCE_DIR := $(addprefix $(LOCAL_PATH)/, res)

LOCAL_STATIC_JAVA_LIBRARIES := alljoyn \
	about \
	android-support-v4 \
	NSCommons

LOCAL_JNI_SHARED_LIBRARIES := liballjoyn_java

include $(BUILD_STATIC_JAVA_LIBRARY)
