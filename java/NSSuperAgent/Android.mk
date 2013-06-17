LOCAL_PATH := $(call my-dir)

# the NSSuperAgent.jar
#==============================================================================

include $(CLEAR_VARS)

LOCAL_MODULE_TAGS := optional

LOCAL_MODULE := NSSuperAgent

LOCAL_SRC_FILES := $(call all-java-files-under, src)
LOCAL_RESOURCE_DIR := $(addprefix $(LOCAL_PATH)/, res)

LOCAL_STATIC_JAVA_LIBRARIES := alljoyn \
	android-support-v4

LOCAL_JNI_SHARED_LIBRARIES := liballjoyn_java

include $(BUILD_STATIC_JAVA_LIBRARY)
