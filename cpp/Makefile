#
# Copyright 2013, Qualcomm Innovation Center, Inc.
#
# All rights reserved.
# This file is licensed under the 3-clause BSD license in the NOTICE.txt file for this project.
# A copy of the 3-clause BSD license is found at: http://opensource.org/licenses/BSD-3-Clause
#
# Unless required by applicable law or agreed to in writing
# software distributed under the license is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the license for the specific language governing permissions and limitations under the license.
#

include $(TOPDIR)/rules.mk

PKG_NAME:=notification
PKG_RELEASE:=1
PKG_VERSION:=1
PKG_BUILD_DEPENDS:=alljoyn
PKG_BUILD_DIR:=$(BUILD_DIR)/alljoyn-3.3.0-src/services/$(PKG_NAME)/cpp
PKG_SOURCE:=$(PKG_NAME)-$(PKG_VERSION).tgz
PKG_SOURCE_URL:=http://isk-repos.qualcomm.com/core/
PKG_MD5SUM:= fe447e677758be4e750c623af38f4871

include $(INCLUDE_DIR)/package.mk

define Package/notification
 SECTION:=lib
 CATEGORY:=Libraries
 TITLE:=AllJoyn Notification Service
 DEPENDS:=+alljoyn +about +libopenssl +libpthread +librt +libstdcpp
endef

ifeq ($(CONFIG_DEBUG),y)
  ALLJOYN_BUILD_VARIANT:=debug
else
  ALLJOYN_BUILD_VARIANT:=release
endif

PKG_INSTALL_DIR:=$(PKG_BUILD_DIR)/build/openwrt/openwrt/$(ALLJOYN_BUILD_VARIANT)/dist
CONFIG_XML_FILE:=$(PKG_BUILD_DIR)/samples/common/config.xml

define Build/Configure
endef

define Build/Compile
	scons -C $(PKG_BUILD_DIR) $(PKG_JOBS) WS=off CPU=openwrt OS=openwrt VARIANT=$(ALLJOYN_BUILD_VARIANT) "TARGET_CC=$$(TARGET_CC)" "TARGET_CXX=$$(TARGET_CXX)" "TARGET_CFLAGS=$$(TARGET_CFLAGS) -fPIC" "TARGET_CPPFLAGS=$$(TARGET_CPPFLAGS) -fPIC" "TARGET_PATH=$$(TARGET_PATH)" "TARGET_LINKFLAGS=$$(TARGET_LDFLAGS)" "TARGET_LINK=$$(TARGET_CC)" "STAGING_DIR=$$(STAGING_DIR)"
endef

define Build/InstallDev
	$(INSTALL_DIR) $(1)/usr/lib
	$(CP) $(PKG_INSTALL_DIR)/services/lib/liballjoyn_notification.so $(1)/usr/lib/
	$(CP) $(PKG_INSTALL_DIR)/services/lib/liballjoyn_notification.a  $(1)/usr/lib/
	$(INSTALL_DIR) $(1)/usr/include/alljoyn/notification
	$(CP) $(PKG_INSTALL_DIR)/services/inc/alljoyn/notification/*.h   $(1)/usr/include/alljoyn/notification/
endef

define Package/notification/install
	$(INSTALL_DIR)  $(1)/usr/bin
	$(INSTALL_BIN)  $(PKG_INSTALL_DIR)/services/bin/ConsumerService   $(1)/usr/bin/
	$(INSTALL_BIN)  $(PKG_INSTALL_DIR)/services/bin/ProducerBasic     $(1)/usr/bin/
	$(INSTALL_BIN)  $(PKG_INSTALL_DIR)/services/bin/ProducerService   $(1)/usr/bin/
	$(INSTALL_BIN)  $(PKG_INSTALL_DIR)/services/bin/TestService       $(1)/usr/bin/
	$(INSTALL_CONF) $(CONFIG_XML_FILE)                                $(1)/usr/bin/
	$(INSTALL_DIR)  $(1)/usr/lib
	$(CP)           $(PKG_INSTALL_DIR)/services/lib/liballjoyn_notification.so $(1)/usr/lib/
endef

$(eval $(call BuildPackage,notification))

