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

#import "QNSPasswordManager.h"
#import "QNSConvertUtil.h"
#import "alljoyn/PasswordManager.h"

@implementation QNSPasswordManager

/**
 Set credentials used for the authentication of thin clients.
 @param authMechanism  Mechanism to use for authentication.
 @param password       Password to use for authentication.
 @return   Returns ER_OK if the credentials was successfully set.
 */
+ (QStatus)SetCredentialsWithAuthMechanism:(NSString*) authMechanism andPassword:(NSString*) password
{
    return (ajn::PasswordManager::SetCredentials(([QNSConvertUtil convertNSStringToQCCString:(authMechanism)]), ([QNSConvertUtil  convertNSStringToQCCString:(password)])));
}

/** internal Get the password set by the user/app
 @return Returns the password set by the user/app.
 */
+ (NSString*)GetPassword
{
    return ([QNSConvertUtil convertQCCStringtoNSString:(ajn::PasswordManager::GetPassword())]);
}

/**
 Get the authMechanism set by the user/app
 @return Returns the authMechanism set by the user/app.
 */
+ (NSString*)GetAuthMechanism
{
    return ([QNSConvertUtil convertQCCStringtoNSString:(ajn::PasswordManager::GetAuthMechanism())]);
}
@end
