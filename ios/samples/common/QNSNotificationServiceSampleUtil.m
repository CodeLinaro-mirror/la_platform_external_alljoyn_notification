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

#import "QNSNotificationServiceSampleUtil.h"

@interface QNSNotificationServiceSampleUtil ()

@property NotificationServiceSampleUtil* notificationServiceSampleUtilHandler;
@property QNSPropertyStoreImpl* qnsPropertyStoreImplHandler;
@property ajn::BusAttachment* ajnBusAttachment;
@property ajn::BusListener* ajnBusListener;

@end

@implementation QNSNotificationServiceSampleUtil

- (id)init
{
    self.notificationServiceSampleUtilHandler = new NotificationServiceSampleUtil;
    return self;
}

//TODO : implement QNSLogger and set it here
/**
 * static method that prepares the BusAttachment
 * @param logger
 * @return the busattachment created. NULL if failed
 */
- (ajn::BusAttachment*)prepareBusAttachment:(ajn::services::GenericLogger*)logger
{
    self.ajnBusAttachment = self.notificationServiceSampleUtilHandler->prepareBusAttachment(logger);

    NSLog(@"ajnBusAttachment is %@", self.ajnBusAttachment ? @"<>null" : @"null");
    //if prepareBusAttachment succesfully made - return a referance to AJNBusAttachment
    return self.ajnBusAttachment ? self.ajnBusAttachment: nil;
}

//TODO why do i have this method also at QNSPropertyStoreImpl
/**
 * static method preparePropertyStore
 * @param appIdHex
 * @param appName
 * @param deviceId
 * @param deviceName
 * @return the property store created. NULL if failed
 */
- (QNSPropertyStoreImpl*)preparePropertyStoreWithAppId:(NSString*)appIdHex AppName:(NSString*)appName deviceID:(NSString*)deviceId deviceName:(NSString*)deviceName
{
    //returned value is PropertyStoreImpl*
    
    QNSConvertUtil* qnsCUtil = [[QNSConvertUtil alloc] init];
    
    self.qnsPropertyStoreImplHandler = [[QNSPropertyStoreImpl alloc] init];
    self.qnsPropertyStoreImplHandler.propertyStoreImplHandler = self.notificationServiceSampleUtilHandler->preparePropertyStore([qnsCUtil convertNSStringToQCCString:appIdHex], [qnsCUtil convertNSStringToQCCString:appName], [qnsCUtil convertNSStringToQCCString:deviceId], [qnsCUtil convertNSStringToQCCString:deviceName]);
      return (self.qnsPropertyStoreImplHandler);
}

//TODO why do i have this method also at QNSPropertyStoreImpl
/**
 * static method prepareAboutService
 * @param bus
 * @param propertyStoreImpl
 * @param busListener
 * @param port
 * @return Qstatus
 */
- (QStatus)prepareAboutService:(ajn::BusAttachment*)bus :(QNSPropertyStoreImpl*)qnsPropertyStoreImpl
:(QNSNotificationBusListener*)qnsBusListener :(uint16_t)port
{    
    return (self.notificationServiceSampleUtilHandler->prepareAboutService(bus, qnsPropertyStoreImpl.propertyStoreImplHandler , qnsBusListener.notificationBusListenerHandler, port));
}


///**
// * static method aboutServiceAnnounce
// * @return Qstatus
// */
- (QStatus)aboutServiceAnnounce
{
    return (self.notificationServiceSampleUtilHandler->aboutServiceAnnounce());
}

/**
 * static method aboutServiceDestory
 * @param bus
 * @param busListener
 * @param port
 */
- (void)aboutServiceDestroy:(ajn::BusAttachment*)bus :(QNSNotificationBusListener*)busListener
{
    self.notificationServiceSampleUtilHandler->aboutServiceDestroy(bus, busListener.notificationBusListenerHandler);
}

/**
 * adds appropriate addMatch to Consumer application
 * @param bus
 * @return status - success/fail
 */
- (QStatus)addSessionlessMatch:(ajn::BusAttachment*)bus
{
    return (self.notificationServiceSampleUtilHandler->addSessionlessMatch(bus));
}

@end
