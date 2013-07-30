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

#import <Foundation/Foundation.h>
#include "RichAudioUrl.h"

@interface QNSRichAudioUrl : NSObject


@property ajn::services::RichAudioUrl* richAudioUrlHandler;

/**
 * Constructor for RichAudioUrl
 * @param language Language of Audio Content
 * @param text     Text of Audio Content
 */
- (QNSRichAudioUrl *)initRichAudioUrlWithLang:(NSString *) language  andUrl:(NSString *) url;

/**
 * Set Language for Audio Content
 * @param language
 */
- (void)setLanguage:(NSString *) language;

/**
 * Get Language for Audio Content
 * @return language
 */
- (NSString *)getLanguage;

/**
 * Set URL for Audio Content
 * @param url
 */
- (void)setUrl:(NSString *)url;

/**
 * Get URL for Audio Content
 * @return url
 */
- (NSString *)getUrl;

@end
