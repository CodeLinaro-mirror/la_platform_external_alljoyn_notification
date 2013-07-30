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

@implementation QNSNotificationText

- (QNSNotificationText *)initWithLang:(NSString *) language andText:(NSString *) text
{
    qcc::String lang = [language UTF8String];
    qcc::String txt = [text UTF8String];
    self.notificationTextHandler = new ajn::services::NotificationText(lang, txt);
    self.language = language;
    self.text = text;
    return self;
}

/**
 * Set Language for Notification
 * @param language
 */
- (void)setLanguage:(NSString *)language
{
//    self.notificationTextHandler->setLanguage([language UTF8String]);
    _language = language;
}

/**
 * Get Language for Notification
 * @return language
 */
- (NSString *)getLanguage
{
    return self.language;
//    qcc::String l = self.notificationTextHandler->getLanguage();
//    return [NSString stringWithUTF8String:l.c_str()];
//    return [NSString stringWithFormat:@"%s",(self.notificationTextHandler->getLanguage()).c_str()];

}

/**
 * Set Text for Notification
 * @param text
 */
- (void)setText:(NSString *)text
{
//    self.notificationTextHandler->setText([text UTF8String]);
    _text = text;
}

/**
 * Get Text for Notification
 * @return text
 */
- (NSString *)getText
{
//    return [NSString stringWithUTF8String:(self.notificationTextHandler->getText().c_str())];
//    qcc::String t = self.notificationTextHandler->getText();
//    return [NSString stringWithUTF8String: t.c_str()];
    
//    return  [NSString stringWithFormat:@"%s", (self.notificationTextHandler->getText()).c_str()];
//    
//    qcc::String l = self.notificationTextHandler->getLanguage();
//    return [NSString stringWithUTF8String:l.c_str()];
    return self.text;
}
@end
