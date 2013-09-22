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

/**
   QNSRichAudioUrl class stores RichAudio urls, a url per language
 */
@interface QNSRichAudioUrl : NSObject

///---------------------
/// @name Properties
///---------------------
/** richAudioUrlHandler */
@property ajn : : services : : RichAudioUrl * richAudioUrlHandler;

#pragma mark – Initializers
///---------------------
/// @name Initialization
///---------------------

/**
   Designated initializer - Returns a QNSRichAudioUrl object by a given parameters.
   @param language Language of Audio Content
   @param url URL for Audio Content
 */
- (QNSRichAudioUrl*)initRichAudioUrlWithLang:(NSString*) language andUrl:(NSString*) url;

#pragma mark – Setters/Getters
///---------------------
/// @name Setters/Getters
///---------------------

/**
   Set Language for Audio Content
   @param language Language of Audio Content
 */
- (void)setLanguage:(NSString*) language;

/**
   Get Language for Audio Content
   @return Language of Audio Content
 */
- (NSString*)getLanguage;

/**
   Set URL for Audio Content
   @param url URL for Audio Content
 */
- (void)setUrl: (NSString*)url;

/**
   Get URL for Audio Content
   @return URL for Audio Content
 */
- (NSString*)getUrl;

@end
