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

PKG_NAME:=notification-service
PKG_RELEASE:=1
PKG_VERSION:=1
PKG_BUILD_DEPENDS:=+about-service +alljoyn
#BUILD_DIR = ~/skifta/build_dir/target-mips_r2_uClibc-0.9.33.2/
#PKG_BUILD_DIR=~/skifta/build_dir/target-mips_r2_uClibc-0.9.33.2/notification-service/
PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)
PKG_SOURCE:=$(PKG_NAME)-$(PKG_VERSION).tgz
PKG_SOURCE_URL:=http://isk-repos.qualcomm.com/core/
PKG_MD5SUM:=7ec27691663d67edf1d3e62f3df4d662

include $(INCLUDE_DIR)/package.mk

define Package/notification-service
 SECTION:net
 CATEGORY:=Network
 TITLE:=iskoot AllJoyn notification-service  
 DEPENDS:=+about-service +alljoyn +libopenssl +libpthread +librt +libstdcpp
endef

define Build/Configure
endef

define Build/Compile
	scons -C $(PKG_BUILD_DIR) $(PKG_JOBS) WS=off CPU=openwrt OS=openwrt "TARGET_CC=$$(TARGET_CC)" "TARGET_CXX=$$(TARGET_CXX)" "TARGET_CFLAGS=$$(TARGET_CFLAGS) -fPIC" "TARGET_CPPFLAGS=$$(TARGET_CPPFLAGS) -fPIC" "TARGET_PATH=$$(TARGET_PATH)" "TARGET_LINKFLAGS=$$(TARGET_LDFLAGS)" "TARGET_LINK=$$(TARGET_CC)" "STAGING_DIR=$$(STAGING_DIR)"
endef

define Build/InstallDev
	$(INSTALL_DIR) $(1)/usr/lib
	$(CP) $(PKG_BUILD_DIR)/build/notification/libnotificationService.so $(1)/usr/lib/
	$(INSTALL_DIR) $(1)/usr/include/notificationService
	$(CP) $(PKG_BUILD_DIR)/inc/alljoyn/notification/*.h    $(1)/usr/include/notificationService/
endef

define Package/notification-service/install
	$(INSTALL_DIR)  $(1)/usr/bin
	$(INSTALL_BIN)  $(PKG_BUILD_DIR)/build/notification/ConsumerService   $(1)/usr/bin/
	$(INSTALL_BIN)  $(PKG_BUILD_DIR)/build/notification/ProducerBasic     $(1)/usr/bin/
	$(INSTALL_BIN)  $(PKG_BUILD_DIR)/build/notification/ProducerService   $(1)/usr/bin/
	$(INSTALL_BIN)  $(PKG_BUILD_DIR)/build/notification/TestService       $(1)/usr/bin/
	$(INSTALL_BIN)  $(PKG_BUILD_DIR)/build/notification/SuperAgent        $(1)/usr/bin/
	$(INSTALL_CONF) $(PKG_BUILD_DIR)/build/config.xml        $(1)/usr/bin/
	$(INSTALL_DIR)  $(1)/usr/lib
	$(CP)           $(PKG_BUILD_DIR)/build/notification/libnotificationService.so $(1)/usr/lib/
endef

$(eval $(call BuildPackage,notification-service))

