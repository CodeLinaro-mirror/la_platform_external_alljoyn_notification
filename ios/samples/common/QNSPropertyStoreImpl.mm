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
#import "QNSConvertUtil.h"
#import <alljoyn/about/PropertyStore.h> //TODO

@implementation QNSPropertyStoreImpl

/**
 * Calls Reset() implemented only for  ConfigService
 * @return status
 */
- (QStatus)Reset
{
    return (self.propertyStoreImplHandler->Reset());
}

/**
 *
 * @param[in] languageTag is the language to use for the action can be NULL meaning default.
 * @param[in] filter describe which properties to read.
 * @param[out] all reference to MsgArg
 * @return status
 */
- (QStatus)ReadAllWithLanguageTag:(NSString*) languageTag andFilter:(QNSFilter) filter andAllMsgArg:(ajn::MsgArg&) all
{
    //    QStatus PropertyStoreImpl::ReadAll(const char* languageTag, Filter filter, MsgArg& all)
//    return (self.propertyStoreImplHandler->ReadAll([QNSConvertUtil convertNSStringToConstChar:(languageTag)], ( Filter)(filter), all));
    return ER_NOT_IMPLEMENTED;
}
/**
 *
 * @param[in] name of the property
 * @param[in] languageTag is the language to use for the action can be NULL meaning default.
 * @param[in] value is a pointer to the data to change.
 * @return status
 */
- (QStatus)UpdatePropertyName:(NSString*) name andLanguageTag:(NSString*)languageTag andValue:(ajn::MsgArg*)value
{
    return (self.propertyStoreImplHandler->Update([QNSConvertUtil convertNSStringToConstChar:(name)], [QNSConvertUtil convertNSStringToConstChar:(languageTag)], value));
}
/**
 *
 * @param[in] name of the property
 * @param[in] languageTag is the language to use for the action can't be NULL.
 * @return[in] status
 */
- (QStatus)DeletePropertyName:(NSString*) name andLanguageTag:(NSString*)languageTag
{
    return (self.propertyStoreImplHandler->Delete([QNSConvertUtil convertNSStringToConstChar:(name)], [QNSConvertUtil convertNSStringToConstChar:(languageTag)]));
}

@end
