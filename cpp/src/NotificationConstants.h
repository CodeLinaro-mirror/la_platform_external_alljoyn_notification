/******************************************************************************
 * Copyright 2013, Qualcomm Innovation Center, Inc.
 *
 *    All rights reserved.
 *    This file is licensed under the 3-clause BSD license in the NOTICE.txt
 *    file for this project. A copy of the 3-clause BSD license is found at:
 *
 *        http://opensource.org/licenses/BSD-3-Clause.
 *
 *    Unless required by applicable law or agreed to in writing, software
 *    distributed under the license is distributed on an "AS IS" BASIS,
 *    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *    See the license for the specific language governing permissions and
 *    limitations under the license.
 ******************************************************************************/

#ifndef NOTIFICATIONCONSTANTS_H_
#define NOTIFICATIONCONSTANTS_H_

#include <qcc/String.h>

/*
 * Common Macros
 */
#define CHECK(x) if ((status = x))  { break; }

namespace ajn {
    namespace services {
        namespace nsConsts {

            static const qcc::String BUS_NAME = "NotificationService";

            static const uint16_t TTL_MIN = 30;
            static const uint16_t TTL_MAX = 43200;

            static const uint16_t UUID_LENGTH = 16;
            static const int16_t ANNOUNCMENT_PORT_NUMBER = 900;

            static const qcc::String TAG_NOTSERVICE = "NotificationService";
            static const qcc::String TAG_NOTSENDER = "NotificationSender";
            static const qcc::String TAG_TRANSPORT = "Transport";
            static const qcc::String TAG_PAYLOADADAPTER = "PayloadAdapter";
            static const qcc::String TAG_TRANSPORT_PRODUCER = "NotificationTransportProducer";
            static const qcc::String TAG_TRANSPORT_CONSUMER = "NotificationTransportConsumer";
            static const qcc::String TAG_TRANSPORT_SUPERAGENT = "NotificationTransportSuperAgent";
            static const qcc::String TAG_NOTIFICATION_RECEIVER = "NotificationReceiver";
            static const qcc::String TAG_NOTIFICATION_ANNOUNCE_LISTENER = "NotificationAnnounceListener";

            static const qcc::String AJPARAM_BOOL = "b";
            static const qcc::String AJPARAM_UINT16 = "q";
            static const qcc::String AJPARAM_STR = "s";
            static const qcc::String AJPARAM_INT = "i";
            static const qcc::String AJPARAM_ARR_BYTE = "ay";
            static const qcc::String AJPARAM_DICT_INT_VAR = "{iv}";
            static const qcc::String AJPARAM_DICT_INT_UINT16 = "{iq}";
            static const qcc::String AJPARAM_DICT_INT_STR = "{is}";
            static const qcc::String AJPARAM_DICT_STR_STR = "{ss}";
            static const qcc::String AJPARAM_DICT_STR_VAR = "{sv}";
            static const qcc::String AJPARAM_ARR_DICT_INT_VAR = "a{iv}";
            static const qcc::String AJPARAM_ARR_DICT_STR_VAR = "a{sv}";
            static const qcc::String AJPARAM_ARR_DICT_STR_STR = "a{ss}";
            static const qcc::String AJPARAM_STRUCT_STR_STR = "(ss)";
            static const qcc::String AJPARAM_ARR_STRUCT_STR_STR = "a(ss)";
            static const qcc::String AJPARAM_ARR_STRUCT_STR_ARR_STR = "a(sas)";
            static const qcc::String AJPARAM_STRUCT_STR_ARR_STR = "(sas)";

            static const int32_t AJ_NOTIFY_NUM_PARAMS = 10;
            static const int32_t AJ_NUM_METADATA_DEFLT_PARAMS = 0;
            static const int32_t RICH_CONTENT_ICON_URL_ATTRIBUTE_KEY = 0;
            static const int32_t RICH_CONTENT_AUDIO_URL_ATTRIBUTE_KEY = 1;
            static const int32_t RICH_CONTENT_ICON_OBJECT_PATH_ATTRIBUTE_KEY = 2;
            static const int32_t RICH_CONTENT_AUDIO_OBJECT_PATH_ATTRIBUTE_KEY = 3;
            static const int32_t CPS_OBJECT_PATH_ATTRIBUTE_KEY = 4;

            static const qcc::String AJ_NOTIFICATION_INTERFACE_NAME = "org.alljoyn.Notification";
            static const qcc::String AJ_PROPERTY_VERSION = "Version";
            static const qcc::String AJ_SIGNAL_METHOD = "notify";
            static const qcc::String AJ_CONSUMER_SERVICE_PATH = "/receiver";
            static const qcc::String AJ_PRODUCER_SERVICE_PATH_PREFIX = "/";
            static const qcc::String AJ_NOTIFY_PARAMS = AJPARAM_UINT16 + AJPARAM_INT + AJPARAM_UINT16 + AJPARAM_STR + AJPARAM_STR + AJPARAM_ARR_BYTE + AJPARAM_STR +
                                                        AJPARAM_ARR_DICT_INT_VAR + AJPARAM_ARR_DICT_STR_STR + AJPARAM_ARR_STRUCT_STR_STR;
            static const qcc::String AJ_NOTIFY_PARAM_NAMES = "version, notificationId, messageType, deviceId, deviceName, appId, appName, attributes, customAttributes, notificationText";
            static const qcc::String AJ_SESSIONLESS_MATCH = "sessionless='t'";
            static const qcc::String AJ_SA_INTERFACE_NAME = "org.alljoyn.Notification.Superagent";

        } //namespace nsConsts
    } //namespace services
} //namespace ajn


#endif /* NOTIFICATIONCONSTANTS_H_ */

