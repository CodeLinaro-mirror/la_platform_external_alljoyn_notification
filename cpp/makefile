# Copyright 2013, Qualcomm Innovation Center, Inc.
#
#    All rights reserved.
#    This file is licensed under the 3-clause BSD license in the NOTICE.txt
#    file for this project. A copy of the 3-clause BSD license is found at:
#
#        http://opensource.org/licenses/BSD-3-Clause.
#
#    Unless required by applicable law or agreed to in writing, software
#    distributed under the license is distributed on an "AS IS" BASIS,
#    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
#    See the license for the specific language governing permissions and
#    limitations under the license.

NOTIFICATION_ROOT=.
NS_libname=notificationService

thirdparty_pkg_srcdir    = $(NOTIFICATION_ROOT)/3rdparty/pkgs
thirdparty_pkg_list      = libssl0.9.8_0.9.8k-7ubuntu8.6_amd64.deb
thirdparty_pkg_list     += 
thirdparty_pkg_targetdir = packages

buildtopdir       = $(NOTIFICATION_ROOT)/build

lib_file     = $(buildtopdir)/lib$(NS_libname).so

###########################################
#
# locations of test apps and sample apps:
#
TESTAPP_TOPDIR    = $(NOTIFICATION_ROOT)/test
SAMPLEAPP_TOPDIR  = $(NOTIFICATION_ROOT)/test/samples

#
# till here for test apps and sample apps
#
###########################################
# test apps:
APP_LIST     = ProducerService ConsumerService TestService SuperAgent
# sample apps:
APP_LIST    += ProducerBasic

ALL_TARGETS  = $(lib_file) $(addprefix $(buildtopdir)/,$(APP_LIST))

###########################################
#
# for packaging:
#
ifndef AJ_NS_VERSION
	AJ_NS_VERSION = DEV-VERSION
endif
ifndef AJ_NS_REVISION
	AJ_NS_REVISION = DEV-REVISION
endif
package_name      = AJ_notification_service-CPP-$(AJ_NS_VERSION).$(AJ_NS_REVISION)
scratch_dir      := $(shell mktemp -u)
temp_package_dir := $(package_name)
package_tar       = $(package_name).tar.bz2
package_tar_location = $(NOTIFICATION_ROOT)
ifndef AJ_ROOT
	AJ_ROOT=../../../3rdParty/trunk/alljoyn
endif
ifndef WS
	WS=check
endif
AJ_daemon         = $(AJ_ROOT)/bin/alljoyn-daemon
AJ_lib            = $(AJ_ROOT)/lib/liballjoyn_c.so
config_files      = $(buildtopdir)/config.xml
third_party_files = $(addprefix $(thirdparty_pkg_srcdir)/,$(thirdparty_pkg_list))
packing_list      = $(AJ_daemon) $(AJ_lib) $(config_files)
#
# till here for packaging
#
###########################################

.PHONY : build-all clean-all package

build-all :
	scons AJ_ROOT=$(AJ_ROOT) WS=$(WS)
		
clean-all :
	scons AJ_ROOT=$(AJ_ROOT) WS=$(WS) -c 
	
package : build-all
		mkdir -p                   $(scratch_dir)/$(temp_package_dir)/$(thirdparty_pkg_targetdir)
		cp $(ALL_TARGETS)          $(scratch_dir)/$(temp_package_dir)
		cp $(packing_list)         $(scratch_dir)/$(temp_package_dir)
		cp -p $(third_party_files) $(scratch_dir)/$(temp_package_dir)/$(thirdparty_pkg_targetdir)
		tar cjf $(package_tar_location)/$(package_tar) -C $(scratch_dir) $(temp_package_dir)
		rm -rf $(scratch_dir)

