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

#include <iostream>

namespace nsConsts {
static const std::string BUS_NAME = "NotificationService";

static const std::string THROW_INIT_SEND = "Error initializing SenderTransport";
static const std::string THROW_INIT_RECEIVE = "Error initializing ReceiverTransport";
static const std::string THROW_NS_NULL_PTR_ACCESSED = "Error - trying to access null pointer";

static const unsigned short int TTL_MIN = 30;
static const unsigned short int TTL_MAX = 43200;

static const unsigned short int SA_SEARCH_TIMEOUT = 60;
static const short int RICHCONTENT_PORT_NUMBER = 75;
static const short int ANNOUNCMENT_PORT_NUMBER = 1000;

static const short int RICH_NOTIFICATION_INTERFACE_VERSION = 1;

static const std::string TAG_NOTSERVICE = "NotificationService";
static const std::string TAG_NOTSENDER = "NotificationSender";
static const std::string TAG_TRANSPORT = "Transport";
static const std::string TAG_PAYLOADADAPTER = "PayloadAdapter";
static const std::string TAG_TRANSPORT_PRODUCER = "NotificationTransportProducer";
static const std::string TAG_TRANSPORT_CONSUMER = "NotificationTransportConsumer";
static const std::string TAG_TRANSPORT_SUPERAGENT = "NotificationTransportSuperAgent";
static const std::string TAG_NOTIFICATION_RECEIVER = "NotificationReceiver";
/*static const std::string TAG_TRANSPORT_SESSIONPORT_LIST = "TransportSessionPortListener";
   static const std::string TAG_RICH_NOTIFICATION_ICON = "RichNotificationRichIcon";
   static const std::string TAG_RICH_NOTIFICATION_AUDIO = "RichNotificationRichAudio"; */
static const std::string TAG_NOTIFICATION_ANNOUNCE = "NotificationAnnounce";


static const std::string AJPARAM_BOOL = "b";
static const std::string AJPARAM_U_INT = "q";
static const std::string AJPARAM_STR = "s";
static const std::string AJPARAM_INT = "i";
static const std::string AJPARAM_ARR_BYTE = "ay";
static const std::string AJPARAM_DICT_INT_VAR = "{iv}";
static const std::string AJPARAM_DICT_INT_U_INT = "{iq}";
static const std::string AJPARAM_DICT_INT_STR = "{is}";
static const std::string AJPARAM_DICT_STR_STR = "{ss}";
static const std::string AJPARAM_ARR_DICT_INT_VAR = "a{iv}";
static const std::string AJPARAM_ARR_DICT_STR_VAR = "a{sv}";
static const std::string AJPARAM_ARR_DICT_STR_STR = "a{ss}";
static const std::string AJPARAM_STRUCT_STR_STR = "(ss)";
static const std::string AJPARAM_ARR_STRUCT_STR_STR = "a(ss)";
static const std::string AJPARAM_ARR_STRUCT_STR = "as";
static const std::string AJPARAM_ARR_STRUCT_STR_ARR_STR = "a(sas)";
static const std::string AJPARAM_STRUCT_STR_ARR_STR = "(sas)";
static const std::string AJPARAM_STRUCT_RICH_CONTAINER = "(sqs)";

static const int AJ_NOTIFY_NUM_PARAMS = 10;
static const int AJ_NUM_METADATA_DEFLT_PARAMS = 0;
static const int RICH_CONTENT_ICON_URL_ATTRIBUTE_KEY = 0;
static const int RICH_CONTENT_AUDIO_URL_ATTRIBUTE_KEY = 1;
static const int RICH_CONTENT_ICON_OBJECT_PATH_ATTRIBUTE_KEY = 2;
static const int RICH_CONTENT_AUDIO_OBJECT_PATH_ATTRIBUTE_KEY = 3;
static const int CPS_OBJECT_PATH_ATTRIBUTE_KEY = 4;

static const std::string AJ_NOTIFICATION_INTERFACE_NAME = "org.alljoyn.Notification";
//  static const std::string AJ_ICON_RICH_NOT_INTERFACE_NAME = "org.alljoyn.RichNotification.Icon";
//  static const std::string AJ_AUDIO_RICH_NOT_INTERFACE_NAME = "org.alljoyn.RichNotification.Audio";
static const std::string AJ_PROPERTY_VERSION = "Version";
static const std::string AJ_PROPERTY_REPLACESTEXT = "ReplacesText";
static const std::string AJ_METHOD_GET_URL = "GetUrl";
static const std::string AJ_SIGNAL_METHOD = "notify";
static const std::string AJ_CONSUMER_SERVICE_PATH = "/receiver";
static const std::string AJ_PRODUCER_SERVICE_PATH_PREFIX = "/";
static const std::string AJ_NOTIFY_PARAMS = AJPARAM_U_INT + AJPARAM_INT + AJPARAM_U_INT + AJPARAM_STR + AJPARAM_STR + AJPARAM_ARR_BYTE + AJPARAM_STR +
                                            AJPARAM_ARR_DICT_INT_VAR + AJPARAM_ARR_DICT_STR_STR + AJPARAM_ARR_STRUCT_STR_STR;

static const std::string AJ_NOTIFY_PARAM_NAMES = "protoVersion, notificationId, attributes, customAttributes, notificationText";
static const std::string AJ_SESSIONLESS_MATCH = "sessionless='t'";
static const std::string AJ_TYPE_MATCH = "type='signal'";
static const std::string AJ_SIGNAL_MATCH = ",member='" + AJ_SIGNAL_METHOD + "'";

static const std::string AJ_INTERFACE_MATCH = "type='signal',interface='" + AJ_NOTIFICATION_INTERFACE_NAME +
                                              "',member='" + AJ_SIGNAL_METHOD + "'," + AJ_SESSIONLESS_MATCH;



static const int AJ_ANNOUNCE_NUM_PARAMS = 4;
static const std::string AJ_ANNOUNCE_INTERFACE_NAME = "org.alljoyn.About";
static const std::string AJ_ANNOUNCE_SIGNAL_METHOD = "Announce";
static const std::string AJ_ANNOUNCE_SERVICE_PATH = "/announcement";
// static const std::string AJ_ANNOUNCE_PARAMS = "sa(sas)a{sv}";
static const std::string AJ_ANNOUNCE_PARAMS = "qqa(sas)a{sv}";
static const std::string AJ_ANNOUNCE_PARAM_NAMES = "version, port, objectDescriptions, serviceMetadata";
// static const std::string AJ_ANNOUNCE_PARAM_NAMES = "serviceName, objectDescriptions, serviceMetadata";
static const std::string AJ_ANNOUNCE_INTERFACE_MATCH = "type='signal',interface='" + AJ_ANNOUNCE_INTERFACE_NAME +
                                                       "',member='" + AJ_ANNOUNCE_SIGNAL_METHOD + "'," + AJ_SESSIONLESS_MATCH;

static const std::string AJ_SA_INTERFACE_NAME = "org.alljoyn.Notification.Superagent";
static const std::string AJ_SA_INTERFACE_MATCH =  AJ_TYPE_MATCH + ",interface='" + AJ_SA_INTERFACE_NAME +
                                                 AJ_SIGNAL_MATCH + AJ_SESSIONLESS_MATCH + ",sender='";

};
#endif /* NOTIFICATIONCONSTANTS_H_ */

