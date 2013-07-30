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

#import "QNSRichAudioUrl.h"

@implementation QNSRichAudioUrl

/**
 * Constructor for RichAudioUrl
 * @param language Language of Audio Content
 * @param text     Text of Audio Content
 */
- (QNSRichAudioUrl *)initRichAudioUrlWithLang:(NSString *) language  andUrl:(NSString *) url
{
    self.richAudioUrlHandler = new ajn::services::RichAudioUrl([language UTF8String], [url UTF8String]);
    return self;
}

/**
 * Set Language for Audio Content
 * @param language
 */
- (void)setLanguage:(NSString *) language
{
    self.richAudioUrlHandler->setLanguage([language UTF8String]);
}

/**
 * Get Language for Audio Content
 * @return language
 */
- (NSString *)getLanguage
{
    return [NSString stringWithUTF8String:(self.richAudioUrlHandler->getLanguage().c_str())];
}

/**
 * Set URL for Audio Content
 * @param url
 */
- (void)setUrl:(NSString *)url
{
    self.richAudioUrlHandler->setUrl([url UTF8String]);
}

/**
 * Get URL for Audio Content
 * @return url
 */
- (NSString *)getUrl
{
    return [NSString stringWithUTF8String:(self.richAudioUrlHandler->getUrl().c_str())];
}

@end
