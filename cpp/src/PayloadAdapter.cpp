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

#include <stdio.h>
#include <sstream>
#include "alljoyn/MsgArg.h"
#include "PayloadAdapter.h"
#include "Transport.h"
#include <alljoyn/notification/Notification.h>
#include "NotificationServiceImpl.h"
#include "NotificationConstants.h"
#include <vector>

using namespace std;
using namespace ajn;
using namespace nsConsts;

int32_t PayloadAdapter::m_MessageId(0);

string PayloadAdapter::TAG = TAG_PAYLOADADAPTER;

bool PayloadAdapter::sendPayload(string const& deviceId, string const& deviceName,
                                 string const& appId, string const& appName,
                                 NotificationMessageType messageType,
                                 vector<NotificationText> const&  notificationText,
                                 map<string, string> const& customAttributes,
                                 unsigned short int ttl,
                                 vector<RichAudioUrl> const& richAudioUrl,
                                 string const& richIconUrl, string const& cpsObjectPath, int messageId)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();

    /* Marshal protoVersion */

    MsgArg protoArg(AJPARAM_U_INT.c_str(), NotificationService::PROTO_VERSION);

    QStatus status;
    int sendMessageId;

    if (!m_MessageId) {
        srand(time(NULL));
        m_MessageId = rand();
    }

    if (messageId)
        sendMessageId = messageId;
    else
        sendMessageId = ++m_MessageId;

    do {

        MsgArg messageIdArg;
        MsgArg messageTypeArg;
        MsgArg deviceIdArg;
        MsgArg deviceNameArg;
        MsgArg appIdArg;
        MsgArg appNameArg;

        if ((status = messageIdArg.Set(AJPARAM_INT.c_str(), sendMessageId)))
            break;

        if ((status = messageTypeArg.Set(AJPARAM_U_INT.c_str(), messageType)))
            break;

        if ((status = deviceIdArg.Set(AJPARAM_STR.c_str(), deviceId.c_str())))
            break;

        if ((status = deviceNameArg.Set(AJPARAM_STR.c_str(), deviceName.c_str())))
            break;

        if ((status = appIdArg.Set(AJPARAM_ARR_BYTE.c_str(), appId.size(), appId.c_str())))
            break;

        if ((status = appNameArg.Set(AJPARAM_STR.c_str(), appName.c_str())))
            break;


        int attrSize = 0;
        if (richIconUrl.length())
            attrSize++;
        if (!richAudioUrl.empty())
            attrSize++;
        if (cpsObjectPath.length())
            attrSize++;

        vector<MsgArg> attributes(attrSize);
        vector<RichAudioUrl>::const_iterator contIter;
        vector<MsgArg> audioContent(richAudioUrl.size());

        int attrIndx = 0;

        if (richIconUrl.length()) {
            MsgArg* richIconUrlArg = new MsgArg(AJPARAM_STR.c_str(), richIconUrl.c_str());

            if ((status = attributes[attrIndx++].Set(AJPARAM_DICT_INT_VAR.c_str(), RICH_CONTENT_ICON_URL_ATTRIBUTE_KEY, richIconUrlArg)))
                break;
        }

        if (!richAudioUrl.empty()) {
            /* Fill the audioContent array using the richAudioUrl passed in
               Then Marshal attributes argument */

            int audioIndx = 0;

            for (contIter = richAudioUrl.begin(); contIter != richAudioUrl.end(); contIter++) {
                if (!(contIter->getLanguage().size()) || !(contIter->getUrl().size())) {
                    if (logger)
                        logger->warn(TAG, "Problem sending message. Cannot send a message with audio content with an empty language/url values.");
                    return false;
                }
                if ((status = audioContent[audioIndx++].Set(AJPARAM_STRUCT_STR_STR.c_str(), contIter->getLanguage().c_str(),
                                                            contIter->getUrl().c_str())))
                    break;
            }

            if (status != ER_OK)
                break;

            MsgArg* richAudioArg = new MsgArg(AJPARAM_ARR_STRUCT_STR_STR.c_str(), audioContent.size(), audioContent.data());
            if ((status = attributes[attrIndx++].Set(AJPARAM_DICT_INT_VAR.c_str(), RICH_CONTENT_AUDIO_URL_ATTRIBUTE_KEY, richAudioArg)))
                break;
        }

        if (cpsObjectPath.length()) {
            MsgArg* cpsObjectPathArg = new MsgArg(AJPARAM_STR.c_str(), cpsObjectPath.c_str());
            if ((status = attributes[attrIndx++].Set(AJPARAM_DICT_INT_VAR.c_str(), CPS_OBJECT_PATH_ATTRIBUTE_KEY, cpsObjectPathArg)))
                break;
        }

        if (status != ER_OK)
            break;


        MsgArg attributesArg;

        if ((status = attributesArg.Set(AJPARAM_ARR_DICT_INT_VAR.c_str(), attrSize, attributes.data())))
            break;

        /* Fill the custom attributes array then using customAttributes
           Then Marshal the custom attributes argument */

        int customAttrIndx = 0;
        vector<MsgArg> sendCustomAttributes(customAttributes.size());
        map<string, string>::const_iterator cAiter;
        for (cAiter = customAttributes.begin(); cAiter != customAttributes.end(); cAiter++) {
            if ((status = sendCustomAttributes[customAttrIndx++].Set(AJPARAM_DICT_STR_STR.c_str(),
                                                                     cAiter->first.c_str(), cAiter->second.c_str())))
                break;
        }

        if (status != ER_OK)
            break;

        MsgArg customAttributesArg;
        if ((status = customAttributesArg.Set(AJPARAM_ARR_DICT_STR_STR.c_str(), customAttributes.size(), sendCustomAttributes.data())))
            break;

        /* Fill the notificationText array using the notifications passed in
           Then Marshal notificationText argument */

        int notifIndx = 0;
        vector<NotificationText>::const_iterator notIter;
        vector<MsgArg> notifications(notificationText.size());

        for (notIter = notificationText.begin(); notIter != notificationText.end(); notIter++) {
            if (!(notIter->getLanguage().size()) || !(notIter->getText().size())) {
                if (logger)
                    logger->warn(TAG, "Problem sending message. Cannot send a message with an empty language/text values.");
                return false;
            }
            if ((status = notifications[notifIndx++].Set(AJPARAM_STRUCT_STR_STR.c_str(), notIter->getLanguage().c_str(),
                                                         notIter->getText().c_str())))
                break;
        }

        if (status != ER_OK)
            break;

        MsgArg notificationTextArg;
        if ((status = notificationTextArg.Set(AJPARAM_ARR_STRUCT_STR_STR.c_str(), notificationText.size(), notifications.data())))
            break;

        MsgArg notificationArgs[AJ_NOTIFY_NUM_PARAMS];
        notificationArgs[0] = protoArg;
        notificationArgs[1] = messageIdArg;
        notificationArgs[2] = messageTypeArg;
        notificationArgs[3] = deviceIdArg;
        notificationArgs[4] = deviceNameArg;
        notificationArgs[5] = appIdArg;
        notificationArgs[6] = appNameArg;
        notificationArgs[7] = attributesArg;
        notificationArgs[8] = customAttributesArg;
        notificationArgs[9] = notificationTextArg;

        Transport* transport = Transport::getInstance();
        return transport->sendNotification(messageType, notificationArgs, ttl);
    } while (0);

    if (logger)
        logger->warn(TAG, "Error occurred.  Could not marshal parameters. Status: " + string(QCC_StatusText(status)));

    return false;
}

void PayloadAdapter::receivePayload(Message& msg)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();

    const MsgArg* protoArg = msg.unwrap()->GetArg(0);
    const MsgArg* messageIdArg = msg.unwrap()->GetArg(1);
    const MsgArg* messageTypeArg = msg.unwrap()->GetArg(2);
    const MsgArg* deviceIdArg = msg.unwrap()->GetArg(3);
    const MsgArg* deviceNameArg = msg.unwrap()->GetArg(4);
    const MsgArg* appIdArg = msg.unwrap()->GetArg(5);
    const MsgArg* appNameArg = msg.unwrap()->GetArg(6);
    const MsgArg* attributesArg = msg.unwrap()->GetArg(7);
    const MsgArg* customAttributesArg = msg.unwrap()->GetArg(8);
    const MsgArg* notificationsArg = msg.unwrap()->GetArg(9);

    QStatus status;

    string sender(msg->GetSender());

    do {
        //Unmarshal protoVersion
        if (protoArg->typeId != ALLJOYN_UINT16) {
            if (logger)
                logger->warn(TAG, "Problem receiving message: Can not Unmarshal this protoVersion argument.");
            return;
        }

        unsigned short int protoVersion;
        if ((status = protoArg->Get(AJPARAM_U_INT.c_str(), &protoVersion)))
            break;

        //Unmarshal messageIdA
        if (messageIdArg->typeId != ALLJOYN_INT32) {
            if (logger)
                logger->warn(TAG, "Problem receiving message: Can not Unmarshal this messageId argument.");
            return;
        }

        int32_t messageId;
        if ((status = messageIdArg->Get(AJPARAM_INT.c_str(), &messageId)))
            break;

        //Unmarshal messageType
        if (messageTypeArg->typeId != ALLJOYN_UINT16) {
            if (logger)
                logger->warn(TAG, "Problem receiving message: Can not Unmarshal this message type argument.");
            return;
        }

        unsigned short int intVal;
        NotificationMessageType messageType;
        if ((status = messageTypeArg->Get(AJPARAM_U_INT.c_str(), &intVal)))
            break;
        messageType = MessageTypeUtil::getMessageType(intVal);


        //Unmarshal deviceId
        if (deviceIdArg->typeId != ALLJOYN_STRING) {
            if (logger)
                logger->warn(TAG, "Problem receiving message: Can not Unmarshal this deviceId argument.");
            return;
        }

        char* deviceIdChar;
        string deviceId;
        if ((status = deviceIdArg->Get(AJPARAM_STR.c_str(), &deviceIdChar)))
            break;
        deviceId = deviceIdChar;

        //Unmarshal deviceName
        if (deviceNameArg->typeId != ALLJOYN_STRING) {
            if (logger)
                logger->warn(TAG, "Problem receiving message: Can not Unmarshal this device Name argument.");
            return;
        }

        char* deviceNameChar;
        string deviceName;
        if ((status = deviceNameArg->Get(AJPARAM_STR.c_str(), &deviceNameChar)))
            break;
        deviceName = deviceNameChar;

        //Unmarshal appId
        if (appIdArg->typeId != ALLJOYN_BYTE_ARRAY) {
            if (logger)
                logger->warn(TAG, "Problem receiving message: Can not Unmarshal this appId argument.");
            return;
        }

        string appId;
        uint8_t* appIdBin;
        size_t len;
        if ((status = appIdArg->Get(AJPARAM_ARR_BYTE.c_str(), &len, &appIdBin)))
            break;

        //appId = (char*)appIdHex;
        unsigned int i;
        static const char* const chars = "0123456789ABCDEF";

        appId.reserve(2 * len);
        for (i = 0; i < len; ++i) {
            const unsigned char c = appIdBin[i];
            appId.push_back(chars[c >> 4]);
            appId.push_back(chars[c & 15]);
        }

        //Unmarshal appName
        if (appNameArg->typeId != ALLJOYN_STRING) {
            if (logger)
                logger->warn(TAG, "Problem receiving message: Can not Unmarshal this app Name argument.");
            return;
        }

        char* appNameChar;
        string appName;
        if ((status = appNameArg->Get(AJPARAM_STR.c_str(), &appNameChar)))
            break;
        appName = appNameChar;

        //Unmarshal Attributes
        if (attributesArg->typeId != ALLJOYN_ARRAY) {
            if (logger)
                logger->warn(TAG, "Problem receiving message: Can not Unmarshal this Attributes argument.");
            return;
        }

        MsgArg*attribEntries;
        size_t attribNum;
        string richIconUrl, cpsObjectPath;
        vector<RichAudioUrl> richAudioUrl;


        if ((status = attributesArg->Get(AJPARAM_ARR_DICT_INT_VAR.c_str(), &attribNum, &attribEntries)))
            break;

        for (size_t i = 0; i < attribNum; i++) {
            int key;
            MsgArg* variant;

            if ((status = attribEntries[i].Get(AJPARAM_DICT_INT_VAR.c_str(), &key, &variant)))
                break;

            switch (key) {
            case RICH_CONTENT_ICON_URL_ATTRIBUTE_KEY:
            {
                char* url;
                if ((status = variant->Get(AJPARAM_STR.c_str(), &url)))
                    break;
                richIconUrl = url;
                break;
            }

            case RICH_CONTENT_AUDIO_URL_ATTRIBUTE_KEY:
            {

                MsgArg*richAudioEntries;
                size_t richAudioNum;

                if ((status = variant->Get(AJPARAM_ARR_STRUCT_STR_STR.c_str(), &richAudioNum, &richAudioEntries)))
                    break;

                for (size_t i = 0; i < richAudioNum; i++) {
                    char*key;
                    char*stringVal;
                    status = richAudioEntries[i].Get(AJPARAM_STRUCT_STR_STR.c_str(), &key, &stringVal);
                    if (status != ER_OK) {
                        if (logger)
                            logger->warn(TAG, "Can not Unmarshal this NotificationText argument");
                        break;
                    }
                    richAudioUrl.push_back(RichAudioUrl(key, stringVal));
                }
                break;
            }

            case CPS_OBJECT_PATH_ATTRIBUTE_KEY:
            {
                char* charCpsObjectPath;
                if ((status = variant->Get(AJPARAM_STR.c_str(), &charCpsObjectPath)))
                    break;
                cpsObjectPath = charCpsObjectPath;
                break;
            }

            default:
                logger->warn(TAG, "Can not Unmarshal this attribute argument");
                break;
            }
        } // for (size_t i = 0; i < attribNum; i++)

        //Unmarshal Custom Attributes
        if (customAttributesArg->typeId != ALLJOYN_ARRAY) {
            if (logger) logger->warn(TAG, "Problem receiving message: Can not Unmarshal this custom Attributes argument.");
            return;
        }

        MsgArg*customAttributesEntries;
        size_t customAttributesNum;
        map<string, string> customAttributes;

        if ((status = customAttributesArg->Get(AJPARAM_ARR_DICT_STR_STR.c_str(), &customAttributesNum, &customAttributesEntries)))
            break;

        for (size_t i = 0; i < customAttributesNum; i++) {
            char*key;
            char*stringVal;
            QStatus status = customAttributesEntries[i].Get(AJPARAM_DICT_STR_STR.c_str(), &key, &stringVal);
            if (status != ER_OK) {
                if (logger)
                    logger->warn(TAG, "Can not Unmarshal this Custom Attribute argument");
                break;
            }
            customAttributes.insert(pair<string, string>(key, stringVal));
        }

        if (status != ER_OK)
            break;
        //Unmarshal NotificationTexts
        if (notificationsArg->typeId != ALLJOYN_ARRAY) {
            if (logger)
                logger->warn(TAG, "Problem receiving message: Can not Unmarshal this NotificationsArg argument.");
            return;
        }

        MsgArg*notTextEntries;
        size_t notTextNum;
        if ((status = notificationsArg->Get(AJPARAM_ARR_STRUCT_STR_STR.c_str(), &notTextNum, &notTextEntries)))
            break;

        vector<NotificationText> text;
        for (size_t i = 0; i < notTextNum; i++) {
            char*key;
            char*stringVal;
            status = notTextEntries[i].Get(AJPARAM_STRUCT_STR_STR.c_str(), &key, &stringVal);
            if (status != ER_OK) {
                if (logger)
                    logger->warn(TAG, "Can not Unmarshal this NotificationText argument");
                break;
            }
            text.push_back(NotificationText(key, stringVal));
        }


        if (status != ER_OK)
            break;

        //Create notification and send it on
        Notification notification(messageId, messageType, deviceId, deviceName,
                                  appId, appName, sender, customAttributes, text, richAudioUrl, richIconUrl, cpsObjectPath);

        Transport* transport = Transport::getInstance();
        transport->onReceivedNotification(notification);
        return;

    } while (0);

    if (logger)
        logger->warn(TAG, "Error occurred.  Could not unmarshal parameters. Status: " + string(QCC_StatusText(status)));

    return;
}


bool PayloadAdapter::checkAnnounceForSuperAgent(Message& msg)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();

    /*const MsgArg* serviceNameArg = msg.unwrap()->GetArg(0);
       const MsgArg* serviceMetaDataArg = msg.unwrap()->GetArg(2); */

    const MsgArg* objectDescriptionsArg = msg.unwrap()->GetArg(2);

    //Unmarshal objectDescriptions
    if (objectDescriptionsArg->typeId != ALLJOYN_ARRAY) {
        if (logger)
            logger->warn(TAG, "Problem receiving announcement: Can not Unmarshal this objectDescription argument.");
        return false;
    }

    QStatus status;
    do {
        MsgArg*objectDescriptionsEntries;
        size_t objectNum;


        if ((status = objectDescriptionsArg->Get(AJPARAM_ARR_STRUCT_STR_ARR_STR.c_str(), &objectNum, &objectDescriptionsEntries)))
            break;

        for (size_t i = 0; i < objectNum; i++) {
            char*key;
            size_t numInterfaces;
            MsgArg* interfaceArgs;

            if ((status = objectDescriptionsEntries[i].Get(AJPARAM_STRUCT_STR_ARR_STR.c_str(), &key, &numInterfaces, &interfaceArgs)))
                break;

            for (size_t j = 0; j < numInterfaces; j++) {
                char*interfaceChar;
                string interface;

                if ((status = interfaceArgs[j].Get(AJPARAM_STR.c_str(), &interfaceChar)))
                    return false;

                interface = interfaceChar;
                if (0 == interface.compare(AJ_SA_INTERFACE_NAME))
                    return true;
            }
        }

        if (status != ER_OK)
            break;

    } while (0);

    if (logger)
        logger->warn(TAG, "Error occurred.  Could not unmarshal parameters. Status: " + string(QCC_StatusText(status)));
    return false;
}
