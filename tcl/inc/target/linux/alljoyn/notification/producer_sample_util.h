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

#ifndef SAMPLE_UTIL_H_
#define SAMPLE_UTIL_H_

void Producer_SetupEnv(int8_t* inputMode);
void GetNotificationFromUser();
void PossiblyDeleteNotification(uint16_t isMessageTime);
void FreeNotification();

#endif /* SAMPLE_UTIL_H_ */

