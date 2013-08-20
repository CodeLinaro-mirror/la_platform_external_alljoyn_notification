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

#import <UIKit/UIKit.h>
#include "QNSPropertyStore.h"
#include "PropertyStoreImpl.h"
#include "NotificationServiceSampleUtil.h"

/**
 QNSPropertyStoreImpl class overview
 */
@interface QNSPropertyStoreImpl : NSObject  <QNSPropertyStore>

///---------------------
/// @name Properties
///---------------------
/** cpp propertyStoreImpl Handler */
@property PropertyStoreImpl* propertyStoreImplHandler;

@end
