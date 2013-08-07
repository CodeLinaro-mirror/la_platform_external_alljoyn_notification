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

#import "QNSPropertyStoreImpl.h"

@implementation QNSPropertyStoreImpl


//- (QNSPropertyStoreImpl*)preparePropertyStore:(NSString*)appIdHex :(NSString*)appName :(NSString*)deviceId :(NSString*)deviceName
//{
//    //convert NSString to qcc::String
//    self.propertyStoreImplHandler = NotificationServiceSampleUtil::preparePropertyStore((qcc::String)[appIdHex UTF8String], (qcc::String)[appName UTF8String],   (qcc::String)[deviceId UTF8String], (qcc::String)[deviceName UTF8String]);
//    return self;
//}
//
//- (QStatus)prepareAboutService:(AJNBusAttachment*)bus :(QNSPropertyStoreImpl*)qnsPropertyStoreImpl :(int)port
////- (QStatus)prepareAboutService:((ajn::BusAttachment)*)bus :(QNSPropertyStoreImpl*)qnsPropertyStoreImpl :(int)port
//{
//    self.ajnBusAttachment = static_cast<ajn::BusAttachment*>(bus.handle);
////    return(NotificationServiceSampleUtil::prepareAboutService(self.ajnBusAttachment, qnsPropertyStoreImpl.propertyStoreImplHandler, port)); //dalit3.2.0
//    
//    return ER_FAIL; //dalit3.2.0
//}

/**
 * Calls Reset() implemented only for  ConfigService
 * @return status
 */
- (QStatus)Reset
{
    return ER_NOT_IMPLEMENTED;
}

/**
 *
 * @param[in] languageTag is the language to use for the action can be NULL meaning default.
 * @param[in] filter describe which properties to read.
 * @param[out] all reference to MsgArg
 * @return status
 */
- (QStatus)ReadAll:(char*)languageTag :(QNSFilter)filter :(ajn::MsgArg)all
{
    return ER_NOT_IMPLEMENTED;
}
/**
 *
 * @param[in] name of the property
 * @param[in] languageTag is the language to use for the action can be NULL meaning default.
 * @param[in] value is a pointer to the data to change.
 * @return status
 */
- (QStatus)Update:(char*) name :(char*)languageTag :(ajn::MsgArg*)value
{
    return ER_NOT_IMPLEMENTED;
}
/**
 *
 * @param[in] name of the property
 * @param[in] languageTag is the language to use for the action can't be NULL.
 * @return[in] status
 */
- (QStatus)Delete:(char*) name :(char*)languageTag
{
    return ER_NOT_IMPLEMENTED;
}

@end
