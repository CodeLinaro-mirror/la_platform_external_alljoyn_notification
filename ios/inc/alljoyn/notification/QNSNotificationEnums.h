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

#ifndef QNSNOTIFICATIONENUMS_H_
#define QNSNOTIFICATIONENUMS_H_


/**
 * @name DBus RequestStatus return values
 */
// @{
typedef enum {
    QNSEMERGENCY = 0,            //!< EMERGENCY - Urgent Message
    QNSWARNING = 1,              //!< WARNING  - Warning Message
    QNSINFO = 2,                     //!< INFO - Informational Message
    QNSMESSAGE_TYPE_CNT = 3,     //!< MESSAGE_TYPE_CNT  - Number of Message Types Defined
    QNSUNSET = 4

} QNSNotificationMessageType;
// @}
#endif