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

#import "QNSNotificationService.h"

@interface QNSNotificationService()

@end
@implementation QNSNotificationService

/**
 * Get Instance of NotificationServiceImpl - singleton implementation
 * @return instance
 */
- (id)init
{
    self.notificationServiceHandler = ajn::services::NotificationService::getInstance();
    return self;
}


- (void)getConfigData:(QNSPropertyStoreImpl*) myPropertyStore :(ajn::MsgArg*) deviceId :(ajn::MsgArg*) deviceName :(ajn::MsgArg*) appId :(ajn::MsgArg*) appName; //TODO: change ajn::MsgArg
{
//    self.notificationServiceHandler->getConfigData(myPropertyStore.propertyStoreImplHandler, deviceId, deviceName, appId, appName); //TODO
}

/**
 *  Initialize Producer side via Transport. Create and
 *  return NotificationSender.
 * @param bus
 * @param store
 * @return NotificationSender instance
 */
- (QNSNotificationSender *)startSend:(ajn::BusAttachment*)bus :(QNSPropertyStoreImpl*)store
{    
    QNSNotificationSender* qnsSender = [[QNSNotificationSender alloc] init];    
    qnsSender.senderHandler = self.notificationServiceHandler->initSend(bus, store.propertyStoreImplHandler); 
    
    if (!qnsSender.senderHandler ) {
        NSLog(@"qnsSender.senderHandler is NULL");
        return nil;
    }
    return qnsSender;
}

/**
 * Initialize Consumer side via Transport.
 * Set NotificationReceiver to given receiver
 * @param bus
 * @param notificationReceiver
 * @return status
 */
- (QStatus)startReceive:(ajn::BusAttachment*)bus :(id<QNSNotificationReceiver>)qnsNotificationReceiver
{
    if (!qnsNotificationReceiver)
    {
        NSLog(@"qnsNotificationReceiver.notificationReceiverHandler in NIL");
        return ER_BAD_ARG_2;
    } else {
    //cast AJNBussAttachment
        NotificationReceiverImpl* notificationReceiver = new NotificationReceiverImpl();
        notificationReceiver->qnsNotificationReceiverHandler=qnsNotificationReceiver;
        
    return (self.notificationServiceHandler->initReceive(bus, notificationReceiver));
    }
}

/**
 * Stops sender but leaves bus and other objects alive
 */
- (void) shutdownSender
{
    self.notificationServiceHandler->shutdownSender();
}

/**
 * Stops receiving but leaves bus and other objects alive
 */
- (void) shutdownReceiver
{
    self.notificationServiceHandler->shutdownReceiver();
}

/**
 * Cleanup and get ready for shutdown
 */
- (void)shutdown
{
    self.notificationServiceHandler->shutdown();
}

/**
 * Disabling superagent mode. Needs to be called before
 * starting receiver
 * @return status
 */
- (QStatus)disableSuperAgent
{
    return (self.notificationServiceHandler->disableSuperAgent());
}

/**
 * Receive GenericLogger* to use for logging
 * @param logger Implementation of GenericLogger
 * @return previous logger
 */
- (ajn::services::GenericLogger*)setLogger:(ajn::services::GenericLogger*) logger
{
    return(self.notificationServiceHandler->setLogger(logger));
}

/**
 * Get the currently-configured logger implementation
 * @return logger Implementation of GenericLogger
 */
- (ajn::services::GenericLogger*)getLogger
{
    return(self.notificationServiceHandler->getLogger());
}

/**
 * Set log level filter for subsequent logging messages
 * @param newLogLevel enum value
 * @return logLevel enum value that was in effect prior to this change
 */
- (ajn::services::Log::LogLevel)setLogLevel:(ajn::services::Log::LogLevel) newLogLevel;
{
    return(self.notificationServiceHandler->setLogLevel(newLogLevel));
}

/**
 * Get log level filter value currently in effect
 * @return logLevel enum value currently in effect
 */
- (ajn::services::Log::LogLevel)getLogLevel
{
    return(self.notificationServiceHandler->getLogLevel());
}

/**
 * Virtual method to get the busAttachment used in the service.
 */
- (ajn::BusAttachment*)getBusAttachment
{
    return(self.notificationServiceHandler->getBusAttachment());
    //TODO: should i check if cpp return NULL?
}

/**
 * Get the Version of the NotificationService
 * @return the NotificationService version
 */
- (uint16_t)getVersion
{
    return self.notificationServiceHandler->getVersion();
}

@end
