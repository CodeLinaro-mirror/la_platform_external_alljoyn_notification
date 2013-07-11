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

#ifndef CONSUMERSAMPLE_H_
#define CONSUMERSAMPLE_H_

#include "alljoyn.h"
#include "alljoyn/notification/NotificationConsumer.h"

/**
 * Initialize the Notification Service
 */
void Consumer_Init();

/**
 * Start the Consumer Service
 */
AJ_Status Consumer_StartService(AJ_BusAttachment* bus, const char* busAddress, uint32_t timeout, uint8_t connected);

/**
 * Function called after service connects
 * @param bus
 */
void Consumer_ConnectedHandler(AJ_BusAttachment* bus);

/**
 * If idle, do work
 * @param bus
 */
void Consumer_IdleConnectedHandler(AJ_BusAttachment* bus);

/**
 * Process the message received
 * @param bus
 * @param msg
 * @param msgStatus
 * @return status - was message handled
 */
Service_Status Consumer_MessageProcessor(AJ_BusAttachment* bus, AJ_Message* msg, AJ_Status*msgStatus);

/**
 * Notify that the session was accepted
 * @param sessionId
 * @param senderBusName
 * @return status - was message handled
 */
Service_Status Consumer_NotifySessionAccepted(uint32_t sessionId, const char*senderBusName);

/**
 * Finish Consumer - called when bus disconnects
 * @param bus
 */
void Consumer_Finish(AJ_BusAttachment* bus);

#endif /* CONSUMERSAMPLE_H_ */
