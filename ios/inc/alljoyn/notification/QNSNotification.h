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

/**
   QNSNotification class
 */

@interface QNSNotification : NSObject

///---------------------
/// @name Properties
///---------------------
/** notificationHandler */
@property ajn::services::Notification* notificationHandler;

/** Temporary array to hold incoming QNSNotificationText objects */
@property NSMutableArray* qnsntArr;

///---------------------
/// @name Initialization
///---------------------
/**
   Designated initializer

   @param messageId            The message id
   @param messageType          The message type
   @param deviceId             The device id
   @param deviceName           The device name
   @param appId                The app id
   @param appName              The app name
   @param sender               The sender name
   @param customAttributes     The notification custom attributes
   @param notificationText     The notification text(s)
   @param richIconUrl          The rich icon url
   @param richAudioUrl         The rich audio url
   @param richIconObjectPath   The rich icon object path
   @param richAudioObjectPath  The rich audio object path
   @param controlPanelServiceObjectPath The control panel service object path
   @return a `QNSNotification` object
 */
- (QNSNotification*)initWithMessageId: (int32_t) messageId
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
   QNSNotification initializer
   @param messageType      The message type
   @param notificationText The notification text(s)
   @return a `QNSNotification` object
 */
- (QNSNotification*)initWithMessageType:(QNSNotificationMessageType) messageType andNotificationText:(NSMutableArray*) notificationText;

///---------------------
/// @name Getters
///---------------------

/**
   Get the ProtoVersion
   @return protoversion The notification proto version
 */
- (int16_t)getVersion;

/**
   Get the device Id
   @return deviceId The notification device id
 */
- (NSString*)getDeviceId;

/**
   Get the Device Name
   @return deviceName
 */
- (NSString*)getDeviceName;

/**
   Get the app Id
   @return appId
 */
- (NSString*)getAppId;

/**
   Get the app Name
   @return appName
 */
- (NSString*)getAppName;

/**
   Get the map of customAttributes
   @return customAttributes
 */
- (NSMutableDictionary*)getCustomAttributes;

/**
   Get the Message Id
   @return notificationId
 */
- (int32_t)getMessageId;

/**
   Get the Sender
   @return Sender
 */
- (NSString*)getSenderBusName;

/**
   Get the MessageType
   @return MessageType
 */
- (QNSNotificationMessageType)getMessageType;

/**
   Get the Notification Text
   @return notificationText
 */
- (NSMutableArray*)getText;

/**
   Get the Rich Icon Url
   @return RichIconUrl
 */
- (NSString*)getRichIconUrl;

/**
   Get the Rich Icon Object Path
   @return richIconObjectPath
 */
- (NSString*)getRichIconObjectPath;

/**
   Get the Rich Audio Object Path
   @return richAudioObjectPath
 */
- (NSString*)getRichAudioObjectPath;

/**
   Get the Rich Audio Urls
   @return RichAudioUrl
 */
- (NSMutableArray*)getRichAudioUrl;

/**
   Get the ControlPanelService object path
   @return ControlPanelServiceObjectPath
 */
- (NSString*)getControlPanelServiceObjectPath;

///---------------------
/// @name Setters
///---------------------

/**
   Set the App Id of the Notification
   @param appId The app id
 */
- (void)setAppId:(NSString*) appId;

/**
   Set the App Name of the Notification
   @param appName The app name
 */
- (void)setAppName:(NSString*) appName;

/**
   Set the Control Panel Service Object Path of the Notification
   @param controlPanelServiceObjectPath The control panel service object path
 */
- (void)setControlPanelServiceObjectPath:(NSString*) controlPanelServiceObjectPath;

/**
   Set the Custom Attributed of the Notification
   @param customAttributes The notification custom attributes
 */
- (void)setCustomAttributes:(NSMutableDictionary*) customAttributes;

/**
   Set the deviceId of the Notification
   @param deviceId The device id
 */
- (void)setDeviceId:(NSString*) deviceId;

/**
   Set the deviceName of the Notification
   @param deviceName The device name
 */
- (void)setDeviceName:(NSString*) deviceName;

/**
   Set the messageId of the Notification
   @param messageId The message id
 */
- (void)setMessageId:(int32_t ) messageId;

/**
   Set the richAudioUrl of the Notification
   @param richAudioUrl The rich audio url
 */
- (void)setRichAudioUrl:(NSMutableArray*) richAudioUrl;

/**
   Set the richIconUrl of the Notification
   @param richIconUrl The rich icon url
 */
- (void)setRichIconUrl:(NSString*) richIconUrl;

/**
   Set the richIconObjectPath of the Notification
   @param richIconObjectPath The rich icon object path
 */
- (void)setRichIconObjectPath:(NSString*) richIconObjectPath;

/**
   Set the richAudioObjectPath of the Notification
   @param richAudioObjectPath  The rich audio object path
 */
- (void)setRichAudioObjectPath:(NSString*) richAudioObjectPath;

/**
   Set the sender name of the Notification
   @param sender The sender name
 */
- (void)setSender:(NSString*) sender;

/**
 * Populate a temporary array to hold incoming QNSNotificationText objects
 * This method is called when a new notification is coming
<<<<<<< HEAD
   @warning When re-implementating this part-method should be removed.
   @bug https://jira.iskoot.com:8443/jira/browse/INIOS-13 QNSNotification: getText should be re-implemented
=======
  @warning When re-implementating this part-method should be removed.
  @bug INIOS-13 QNSNotification: getText should be re-implemented 
>>>>>>> remove jira url(has iskoot in it)
 */
- (void)createQnsNotificationTextArray;
@end
#endif