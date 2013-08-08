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
#import "QNSConvertUtil.h"

@implementation QNSRichAudioUrl
/**
 * Constructor for RichAudioUrl
 * @param language Language of Audio Content
 * @param text     Text of Audio Content
 */
- (QNSRichAudioUrl*)initRichAudioUrlWithLang:(NSString*) language  andUrl:(NSString*) url
{
    self.richAudioUrlHandler = new ajn::services::RichAudioUrl([QNSConvertUtil convertNSStringToQCCString:(language)],[QNSConvertUtil convertNSStringToQCCString:(url)]);
    return self;
}

/**
 * Set Language for Audio Content
 * @param language
 */
- (void)setLanguage:(NSString*) language
{
    self.richAudioUrlHandler->setLanguage([QNSConvertUtil convertNSStringToQCCString:(language)]);
}

/**
 * Get Language for Audio Content
 * @return language
 */
- (NSString*)getLanguage
{
    return ([QNSConvertUtil convertQCCStringtoNSStringTo:(self.richAudioUrlHandler->getLanguage())]);
}

/**
 * Set URL for Audio Content
 * @param url
 */
- (void)setUrl:(NSString*)url
{
    self.richAudioUrlHandler->setUrl([QNSConvertUtil convertNSStringToQCCString:(url)]);
}

/**
 * Get URL for Audio Content
 * @return url
 */
- (NSString*)getUrl
{
    return ([QNSConvertUtil convertQCCStringtoNSStringTo:(self.richAudioUrlHandler->getUrl())]);
}

@end
