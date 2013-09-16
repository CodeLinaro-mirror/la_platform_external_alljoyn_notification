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

#import "QNSNotificationText.h"
#include "QNSConvertUtil.h"

@implementation QNSNotificationText
- (QNSNotificationText*)initWithLang:(NSString*) language andText:(NSString*) text
{
    self.notificationTextHandler = new ajn::services::NotificationText([QNSConvertUtil convertNSStringToQCCString:(language)], [QNSConvertUtil convertNSStringToQCCString:(text)]);
    self.language = language; //TODO INIOS-13 remove
    self.text = text; //TODO INIOS-13 remove
    return self;
}

/**
 * Set Language for Notification
 * @param language
 */
- (void)setLanguage:(NSString*) language
{
    //    self.notificationTextHandler->setLanguage([QNSConvertUtil convertNSStringToQCCString:(language)]);
    _language = language; //TODO INIOS-13 remove
}

/**
 * Get Language for Notification
 * @return language
 */
- (NSString*)getLanguage
{
    //    return ([QNSConvertUtil  convertQCCStringtoNSString:(self.notificationTextHandler->getLanguage())]);
    return self.language;
}

/**
 * Set Text for Notification
 * @param text
 */
- (void)setText:(NSString*) text
{
    //    self.notificationTextHandler->setLanguage([QNSConvertUtil convertNSStringToQCCString:(text)]);
    _text = text; //TODO INIOS-13 remove
}

/**
 * Get Text for Notification
 * @return text
 */
- (NSString*)getText
{
    //    return ([QNSConvertUtil  convertQCCStringtoNSString:(self.notificationTextHandler->getText())]);
    return self.text;
}
@end
