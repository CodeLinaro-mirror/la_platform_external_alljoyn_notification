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

#import "QNSNotification.h"
#include "QNSConvertUtil.h"

@interface QNSNotification ()

- (ajn::services::NotificationMessageType)convertQNSNMessageType:(QNSNotificationMessageType) qnsnMessageType;
- (std::map<qcc::String, qcc::String>)convertQNSCustomAttributes:(NSMutableDictionary *) qnsCustomAttributes;
- (std::vector<ajn::services::NotificationText>)convertQNSNotificationText:(NSMutableArray *) qnsnTextArr;
- (std::vector<ajn::services::RichAudioUrl>)convertQNSRichAudioUrl:(NSMutableArray *) qnsRichAudioUrlArr;
- (void)createQnsNotificationTextArray;

@end

@implementation QNSNotification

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
       controlPanelServiceObjectPath:(NSString*) controlPanelServiceObjectPath
{
    self.notificationHandler = new ajn::services::Notification::Notification(messageId,
                                                                             [self convertQNSNMessageType:(messageType)],
                                                                             [deviceId UTF8String],
                                                                             [deviceName UTF8String],
                                                                             [appId UTF8String],
                                                                             [appName UTF8String],
                                                                             [sender UTF8String],
                                                                             [self convertQNSCustomAttributes:(customAttributes)],
                                                                             [self convertQNSNotificationText:(notificationText)],
                                                                             [richIconUrl UTF8String],
                                                                             [self convertQNSRichAudioUrl:(richAudioUrl)],
                                                                             [richIconObjectPath UTF8String],
                                                                             [richAudioObjectPath UTF8String],
                                                                             [controlPanelServiceObjectPath UTF8String]);
    //    [self createQnsNotificationTextArray ];
    return self;
}


/**
 * Construct for Notification
 * @param messageType
 * @param notificationText
 */
- (QNSNotification*)initWithMessageType:(QNSNotificationMessageType) messageType andNotificationText:(NSMutableArray*) notificationText
{
    //covert parameters from obj-c to cpp
    NSMutableDictionary* tmpCustomAttributesDictionary = [[NSMutableDictionary alloc] init];
    NSMutableArray* tmpRichAudioUrlArr = [[NSMutableArray alloc] init];
    
    self = [self initWithMessageId:(-1) messageType:(messageType) deviceId:(@"") deviceName:(@"") appId:(@"") appName:(@"") sender:(@"") customAttributes:(tmpCustomAttributesDictionary) notificationText:(notificationText) richIconUrl:(@"") richAudioUrl:(tmpRichAudioUrlArr) richIconObjectPath:(@"") richAudioObjectPath:(@"") controlPanelServiceObjectPath:(@"")];
    return self;
}

//Getters
//TODO: cleanup getters

/**
 * Get the Version
 * @return version
 */
- (int16_t)getVersion
{
    return (self.notificationHandler->getVersion());
}

/**
 * Get the device Id
 * @return deviceId
 */
- (NSString*)getDeviceId
{
    return self.notificationHandler->getDeviceId() ? ([QNSConvertUtil convertConstCharToNSString:(self.notificationHandler->getDeviceId())]) : nil;
}

/**
 * Get the Device Name
 * @return deviceName
 */
- (NSString*)getDeviceName
{
    return self.notificationHandler->getDeviceName() ? ([QNSConvertUtil convertConstCharToNSString:(self.notificationHandler->getDeviceName())]) : nil;
}

/**
 * Get the app Id
 * @return appId
 */
- (NSString*)getAppId
{
    return self.notificationHandler->getAppId() ? ([QNSConvertUtil convertConstCharToNSString:(self.notificationHandler->getAppId())]) : nil;
}

/**
 * Get the app Name
 * @return appName
 */
- (NSString*)getAppName
{
    return self.notificationHandler->getAppName() ? ([QNSConvertUtil convertConstCharToNSString:(self.notificationHandler->getAppName())]) : nil;
}

/**
 * Get the map of customAttributes
 * @return customAttributes
 */
//const std::map<qcc::String, qcc::String>& getCustomAttributes() const //TODO
- (NSMutableDictionary*)getCustomAttributes
{
    std::map<qcc::String, qcc::String> customAttributesMap;
    std::map<qcc::String, qcc::String>::iterator cIt;       //const_it?

//    std::map<const char*, const char*> customAttributesMap;
//    std::map<const char*, const char*>::iterator cIt;       //const_it?
    
    NSMutableDictionary *customAttributesDictionary = [[NSMutableDictionary alloc] init];

    //call cpp getCustomAttributes(returns map)
    //returns const std::map<qcc::String, qcc::String>
    customAttributesMap = self.notificationHandler->getCustomAttributes();
    //translate cpp returned value to obj-c (map to dictionary)
    for(cIt=customAttributesMap.begin(); cIt!=customAttributesMap.end(); ++cIt)
    {
        //insert key/value into the dictionary
//           [customAttributesDictionary setValue:([NSString stringWithUTF8String:(cIt->second)]) forKey:([NSString stringWithUTF8String:(cIt->first)])];
        [customAttributesDictionary setValue:([NSString stringWithUTF8String:((cIt->second).c_str())]) forKey:([NSString stringWithUTF8String:((cIt->first).c_str())])];
    }
    return customAttributesDictionary;
}

/**
 * Get the Message Id
 * @return notificationId
 */
- (int32_t)getMessageId
{
    return (self.notificationHandler->getMessageId());
}

/**
 * Get the Sender
 * @return Sender
 */
- (NSString*)getSenderBusName
{
    return self.notificationHandler->getSenderBusName() ? ([QNSConvertUtil convertConstCharToNSString:(self.notificationHandler->getSenderBusName())]) : nil;
}

/**
 * Get the MessageType
 * @return MessageType
 */
//  const NotificationMessageType getMessageType() const //TODO
- (QNSNotificationMessageType)getMessageType
{
    return (QNSNotificationMessageType)(self.notificationHandler->getMessageType());
}



/**
 * Get the Notification Text
 * @return notificationText
 */
- (NSMutableArray*)getText
{
//    std::vector<ajn::services::NotificationText> ntVect; //cpp vector
////    NSMutableArray *qnsntArr = [[NSMutableArray alloc] init];           //
//
//    ntVect = self.notificationHandler->getText();
//    //convert cpp returned value to obj-c (std::vector<NotificationText> to NSMutableArray) // TODO
//    //for ( size_t &i : nNotificationTextArr )
//    
//    for (size_t i=0; i < ntVect.size(); i++)
//    {
//        QNSNotificationText *qnsNt = [[QNSNotificationText alloc] init];
//        qnsNt.notificationTextHandler = &(ntVect.at(i));         //cpp
//        
//        qcc::String cl = qnsNt.notificationTextHandler->getLanguage();
//        qcc::String ct = qnsNt.notificationTextHandler->getText();
//        NSString *l = [NSString stringWithUTF8String:cl.c_str()];
//        NSString *t = [NSString stringWithUTF8String:ct.c_str()];
//        NSLog(@"lang: %@ txt: %@",l,t);
//        
//        [self.qnsntArr addObject:(qnsNt)];
//   
//    }
//    
//    for (QNSNotificationText *nt in qnsntArr)
//    {
//        //lang using obj
//        NSLog(@"Lang Obj-c: %@", [nt getLanguage]);
//        //lang direct cpp
//        qcc::String cppl = nt.notificationTextHandler->getLanguage();
//        NSString * ocl = [NSString stringWithUTF8String:cppl.c_str()];
//        NSLog(@"Lang cpp: %@", ocl);
//
//        
//        NSLog(@"Text Obj-c: %@", [nt getText]);
//        //lang direct cpp
//        qcc::String cppt = nt.notificationTextHandler->getText();
//        NSString * oct = [NSString stringWithUTF8String:cppt.c_str()];
//        NSLog(@"Lang cpp: %@", oct);
//    }

    return self.qnsntArr;
//    return [self.qnsntArr copy];
    
    
//    for (size_t i=0; i < ntVect.size(); i++)
//    {
//        QNSNotificationText *qnsNt = [[QNSNotificationText alloc] init];
//        qnsNt.notificationTextHandler = 
//        qnsNt.notificationTextHandler = &ntVect.at(i);
//        [qnsntArr addObject:(qnsNt)];
//    }
//    return qnsntArr;
}

/**
 * Get the Rich Icon Url
 * @return RichIconUrl
 */
- (NSString*)getRichIconUrl
{
    return self.notificationHandler->getRichIconUrl() ? ([QNSConvertUtil convertConstCharToNSString:(self.notificationHandler->getRichIconUrl())]) : nil;
}

/**
 * Get the Rich Icon Object Path
 * @return richIconObjectPath
 */
- (NSString*)getRichIconObjectPath
{
    return self.notificationHandler->getRichIconUrl() ? ([QNSConvertUtil convertConstCharToNSString:(self.notificationHandler->getRichIconObjectPath())]) : nil;
}

/**
 * Get the Rich Audio Object Path
 * @return richAudioObjectPath
 */
- (NSString*)getRichAudioObjectPath
{
    return self.notificationHandler->getRichIconUrl() ? ([QNSConvertUtil convertConstCharToNSString:(self.notificationHandler->getRichAudioObjectPath())]) : nil;
}

/**
 * Get the Rich Audio Urls
 * @return RichAudioUrl
 */
//const std::vector<RichAudioUrl>& getRichAudioUrl() const; //TODO
- (NSMutableArray *)getRichAudioUrl
{
    std::vector<ajn::services::RichAudioUrl> nRichAudioUrlVect;
    NSMutableArray *tmpArray = [[NSMutableArray alloc] init];
    QNSRichAudioUrl *qnsRau = [[QNSRichAudioUrl alloc] init];
    
    //call cpp getRichAudioUrl (returns std::vector<RichAudioUrl>)
    nRichAudioUrlVect = self.notificationHandler->getRichAudioUrl();
    //for ( size_t &i : nRichAudioUrl )
    
    for (size_t i=0; i < nRichAudioUrlVect.size(); i++)
    {
        qnsRau.richAudioUrlHandler = &nRichAudioUrlVect.at(i);
        [tmpArray addObject:(qnsRau)];
    }
    return tmpArray;   
}

/**
 * Get the ControlPanelService object path
 * @return ControlPanelServiceObjectPath
 */
- (NSString*)getControlPanelServiceObjectPath
{
    return self.notificationHandler->getControlPanelServiceObjectPath() ? ([QNSConvertUtil convertConstCharToNSString:(self.notificationHandler->getControlPanelServiceObjectPath())]) : nil;
}

//Setters

/**
 * Set the App Id of the Notification
 * @param appId
 */
- (void)setAppId:(NSString*) appId
{
    self.notificationHandler->setAppId([appId UTF8String]);
}

/**
 * Set the App Name of the Notification
 * @param appName
 */
- (void)setAppName:(NSString*) appName
{
    self.notificationHandler->setAppName([appName UTF8String]);
}

/**
 * Set the Control Panel Service Object Path of the Notification
 * @param controlPanelServiceObjectPath
 */
- (void)setControlPanelServiceObjectPath:(NSString*) controlPanelServiceObjectPath
{
    NSLog(@"setControlPanelServiceObjectPath");
    self.notificationHandler->setControlPanelServiceObjectPath([controlPanelServiceObjectPath UTF8String]);
}

/**
 * Set the Custom Attributed of the Notification
 * @param customAttributes
 */
- (void)setCustomAttributes:(NSMutableDictionary*) customAttributes
{
    self.notificationHandler->setCustomAttributes([self convertQNSCustomAttributes:(customAttributes)]);
}

/**
 * Set the deviceId of the Notification
 * @param deviceId
 */
- (void)setDeviceId:(NSString*) deviceId
{
    self.notificationHandler->setDeviceId([deviceId UTF8String]);
}

/**
 * Set the deviceName of the Notification
 * @param deviceName
 */
- (void)setDeviceName:(NSString*) deviceName
{
    self.notificationHandler->setDeviceName([deviceName UTF8String]);
}

/**
 * Set the messageId of the Notification
 * @param messageId
 */
- (void)setMessageId:(int32_t) messageId
{
    self.notificationHandler->setMessageId(messageId);
}

/**
 * Set the richAudioUrl of the Notification
 * @param richAudioUrl
 */
- (void)setRichAudioUrl:(NSMutableArray*) richAudioUrl
{
    self.notificationHandler->setRichAudioUrl([self convertQNSRichAudioUrl:(richAudioUrl)]);
}
                                                                                                                                                                                                                                                                                                                                                                                                                                       
/**
 * Set the richIconUrl of the Notification
 * @param richIconUrl
 */
- (void)setRichIconUrl:(NSString*) richIconUrl
{
    self.notificationHandler->setRichIconUrl([richIconUrl UTF8String]);
}

/**
 * Set the richIconObjectPath of the Notification
 * @param richIconObjectPath
 */
- (void)setRichIconObjectPath:(NSString*) richIconObjectPath
{
    self.notificationHandler->setRichIconObjectPath([richIconObjectPath UTF8String]);
}

/**
 * Set the richAudioObjectPath of the Notification
 * @param richAudioObjectPath
 */
- (void)setRichAudioObjectPath:(NSString*) richAudioObjectPath
{
    self.notificationHandler->setRichAudioObjectPath([richAudioObjectPath UTF8String]);
}

/**
 * Set the sender of the Notification
 * @param sender
 */
- (void)setSender:(NSString *) sender
{
    self.notificationHandler->setSender([sender UTF8String]);
}


/**
 * Convert QNSNMessageType to NotificationMessageType
 * @param qnsnMessageType
 */
- (ajn::services::NotificationMessageType)convertQNSNMessageType:(QNSNotificationMessageType) qnsnMessageType
{
    return (ajn::services::NotificationMessageType)qnsnMessageType;
}

/**
 * Convert QNSCustomAttributes NSMutableDictionary to CustomAttributes std::map
 * @param qnsCustomAttributes
 */
- (std::map<qcc::String, qcc::String>)convertQNSCustomAttributes:(NSMutableDictionary *) qnsCustomAttributes
{
    std::map<qcc::String, qcc::String> nmap;
    NSEnumerator *enumerator = [qnsCustomAttributes keyEnumerator]; //must i use  NSFastEnumeration?
    id key;
    while ((key = [enumerator nextObject])) {
        /* put key and value in the map */
//        nmap.insert(std::make_pair([key UTF8String],[[qnsCustomAttributes objectForKey:(key)] UTF8String]));
        nmap.insert(std::make_pair([key cStringUsingEncoding:NSUTF8StringEncoding],[[qnsCustomAttributes objectForKey:(key)] cStringUsingEncoding:NSUTF8StringEncoding])); //TODO test as we switch from char* to qcc::String
    }
    return nmap;
}

/**
 * Convert QNSNotificationText NSMutableArray to NotificationText std::vector
 * @param qnsnTextArr
 */
- (std::vector<ajn::services::NotificationText>)convertQNSNotificationText:(NSMutableArray *) qnsnTextArr
{
    std::vector<ajn::services::NotificationText> nNotificationTextVect;
    //for ( auto &i : qnsnTextArr )
    
    for (QNSNotificationText* t_QNSNotificationText in qnsnTextArr)
    {
        nNotificationTextVect.push_back(*(t_QNSNotificationText.notificationTextHandler));
    }
    
    return nNotificationTextVect;
}

/**
 * Convert QNSRichAudioUrl NSMutableArray to RichAudioUrl std::vector
 * @param qnsRichAudioUrlArr
 */
- (std::vector<ajn::services::RichAudioUrl>)convertQNSRichAudioUrl:(NSMutableArray *) qnsRichAudioUrlArr
{
    std::vector<ajn::services::RichAudioUrl> nRichAudioUrlVect;
    //for ( auto &i : qnsRichAudioUrlArr
    
    NSLog(@"convertQNSRichAudioUrl");
    
    //qnsRichAudioUrlArr has NSString -> we should translate ity into  QNSRichAudioUrl object
    for (QNSRichAudioUrl* t_QNSRichAudioUrl in qnsRichAudioUrlArr)
    {
        nRichAudioUrlVect.push_back(*(t_QNSRichAudioUrl.richAudioUrlHandler));
        NSLog(@"convertQNSRichAudioUrl - push_back");
    }
    
    return nRichAudioUrlVect;
}


- (void)createQnsNotificationTextArray
{
    self.qnsntArr = [[NSMutableArray alloc] init];
    std::vector<ajn::services::NotificationText> ntVect; //cpp vector
    
    ntVect = self.notificationHandler->getText();
    
    for (size_t i=0; i < ntVect.size(); i++)
    {
        QNSNotificationText *qnsNt = [[QNSNotificationText alloc] init];
        //        qnsNt.notificationTextHandler = &(ntVect.at(i));         //cpp
        
        //get lang and text from the object at i
        
        
        qcc::String cppl = ntVect.at(i).getLanguage();
        NSString * ocl = [NSString stringWithUTF8String:cppl.c_str()];
        [qnsNt setLanguage:ocl];
        qcc::String cppt = ntVect.at(i).getText();
        NSString * oct = [NSString stringWithUTF8String:cppt.c_str()];
        [qnsNt setText:oct];
        
        //lang using obj
        //        NSLog(@"Lang Obj-c: %@", [nt getLanguage]);
        //        //lang direct cpp
        //        qcc::String cppl = nt.notificationTextHandler->getLanguage();
        //        //        NSString * ocl = [NSString stringWithUTF8String:cppl.c_str()];
        //        NSLog(@"Lang cpp: %@", ocl);
        //
        //
        //        NSLog(@"Text Obj-c: %@", [nt getText]);
        //        //lang direct cpp
        //        qcc::String cppt = nt.notificationTextHandler->getText();
        //        NSString * oct = [NSString stringWithUTF8String:cppt.c_str()];
        //        NSLog(@"Lang cpp: %@", oct);
        
        
        //read the cpp lan&text
        //        qcc::String cl = qnsNt.notificationTextHandler->getLanguage();
        //        qcc::String ct = qnsNt.notificationTextHandler->getText();
        //        NSString *l = [NSString stringWithUTF8String:cl.c_str()];
        //        NSString *t = [NSString stringWithUTF8String:ct.c_str()];
        //        NSLog(@"lang: %@ txt: %@",l,t);
        //
        [self.qnsntArr addObject:(qnsNt)];
    }
    
}

@end
