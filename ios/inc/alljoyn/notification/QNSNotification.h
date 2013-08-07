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


#ifndef QNSNOTIFICATION_H_
#define QNSNOTIFICATION_H_

#import <Foundation/Foundation.h>
#include "alljoyn/notification/Notification.h"
#include "QNSNotificationEnums.h"
#include "QNSRichAudioUrl.h"
#include "QNSNotificationText.h"
#include "QNSConvertUtil.h"


@interface QNSNotification : NSObject
@property ajn::services::Notification* notificationHandler;
@property NSMutableArray* qnsntArr;

/**
 * Constructor for Notification
 * @param messageId
 * @param messageType
 * @param deviceId
 * @param deviceName
 * @param appId
 * @param appName
 * @param sender
 * @param customAttributes
 * @param notificationText
 * @param richIconUrl
 * @param richAudioUrl
 * @param richIconObjectPath
 * @param richAudioObjectPath
 * @param controlPanelServiceObjectPath
 */
-(QNSNotification*)initWithMessageId: (int32_t) messageId
                         messageType:(QNSNotificationMessageType) messageType
                            deviceId:(NSString*) deviceId
                          deviceName:(NSString*) deviceName
                               appId:(NSString*) appId
                             appName:(NSString*) appName
                              sender:(NSString*) sender
                    customAttributes:(NSMutableDictionary*) customAttributes
                    notificationText:(NSMutableArray*) notificationText
                         richIconUrl:(NSString*) richIconUrl
                        richAudioUrl:(NSMutableArray*) richAudioUrl
                  richIconObjectPath:(NSString*) richIconObjectPath
                 richAudioObjectPath:(NSString*) richAudioObjectPath
       controlPanelServiceObjectPath:(NSString*) controlPanelServiceObjectPath;

/**
 * Construct for Notification
 * @param messageType
 * @param notificationText
 */
- (QNSNotification*)initWithMessageType:(QNSNotificationMessageType) messageType andNotificationText:(NSMutableArray*) notificationText;

//Getters

/**
 * Get the ProtoVersion
 * @return protoversion
 */
- (int16_t)getVersion;
//const uint16_t getProtoVersion() const;

/**
 * Get the device Id
 * @return deviceId
 */
- (NSString*)getDeviceId;

/**
 * Get the Device Name
 * @return deviceName
 */
- (NSString*)getDeviceName;

/**
 * Get the app Id
 * @return appId
 */
- (NSString*)getAppId;

/**
 * Get the app Name
 * @return appName
 */
- (NSString*)getAppName;

/**
 * Get the map of customAttributes
 * @return customAttributes
 */
//const std::map<qcc::String, qcc::String>& getCustomAttributes() const; //TODO
- (NSMutableDictionary*)getCustomAttributes;

/**
 * Get the Message Id
 * @return notificationId
 */
- (int32_t)getMessageId;

/**
 * Get the Sender
 * @return Sender
 */
- (NSString*)getSenderBusName;

/**
 * Get the MessageType
 * @return MessageType
 */
//  const NotificationMessageType getMessageType() const; //TODO
- (QNSNotificationMessageType)getMessageType;

/**
 * Get the Notification Text
 * @return notificationText
 */
//const std::vector<NotificationText>& getText; //TODO
//- (std::vector<NotificationText>)getText;
- (NSMutableArray*)getText;

/**
 * Get the Rich Icon Url
 * @return RichIconUrl
 */
- (NSString*)getRichIconUrl;

/**
 * Get the Rich Icon Object Path
 * @return richIconObjectPath
 */
- (NSString*)getRichIconObjectPath;

/**
 * Get the Rich Audio Object Path
 * @return richAudioObjectPath
 */
- (NSString*)getRichAudioObjectPath;

/**
 * Get the Rich Audio Urls
 * @return RichAudioUrl
 */
//const std::vector<RichAudioUrl>& getRichAudioUrl() const; //TODO
- (NSMutableArray*)getRichAudioUrl;

/**
 * Get the ControlPanelService object path
 * @return ControlPanelServiceObjectPath
 */
- (NSString*)getControlPanelServiceObjectPath;

//Setters

/**
 * Set the App Id of the Notification
 * @param appId
 */
- (void)setAppId:(NSString*) appId;

/**
 * Set the App Name of the Notification
 * @param appName
 */
- (void)setAppName:(NSString*) appName;

/**
 * Set the Control Panel Service Object Path of the Notification
 * @param controlPanelServiceObjectPath
 */
- (void)setControlPanelServiceObjectPath:(NSString*) controlPanelServiceObjectPath;

/**
 * Set the Custom Attributed of the Notification
 * @param customAttributes
 */
- (void)setCustomAttributes:(NSMutableDictionary*) customAttributes;

/**
 * Set the deviceId of the Notification
 * @param deviceId
 */
- (void)setDeviceId:(NSString*) deviceId;

/**
 * Set the deviceName of the Notification
 * @param deviceName
 */
- (void)setDeviceName:(NSString*) deviceName;

/**
 * Set the messageId of the Notification
 * @param messageId
 */
- (void)setMessageId:(int32_t ) messageId;

/**
 * Set the richAudioUrl of the Notification
 * @param richAudioUrl
 */
- (void)setRichAudioUrl:(NSMutableArray*) richAudioUrl;

/**
 * Set the richIconUrl of the Notification
 * @param richIconUrl
 */
- (void)setRichIconUrl:(NSString*) richIconUrl;

/**
 * Set the richIconObjectPath of the Notification
 * @param richIconObjectPath
 */
- (void)setRichIconObjectPath:(NSString*) richIconObjectPath;

/**
 * Set the richAudioObjectPath of the Notification
 * @param richAudioObjectPath
 */
- (void)setRichAudioObjectPath:(NSString*) richAudioObjectPath;

/**
 * Set the sender of the Notification
 * @param sender
 */
- (void)setSender:(NSString*) sender;

- (void)createQnsNotificationTextArray;

@end
#endif