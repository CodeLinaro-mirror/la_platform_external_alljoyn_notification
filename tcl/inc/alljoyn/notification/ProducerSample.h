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

#ifndef PRODUCERSAMPLE_H_
#define PRODUCERSAMPLE_H_

#include <Apps_Common.h>

/*
 * Functions to be implemented by Application
 */

/**
 * Initialize the Notification Service
 */
void Producer_Init();

/**
 * Function called after service connects
 * @param bus
 * @return status - was message handled
 */
AJ_Status Producer_ConnectedHandler(AJ_BusAttachment* bus);

/**
 * If idle, do work
 * @param bus
 */
void Producer_DoWork(AJ_BusAttachment* bus);

/**
 * MessageProcessor function for the producer
 * @param bus
 * @param msg
 * @param msgStatus
 * @return status - was message handled
 */
Service_Status Producer_MessageProcessor(AJ_BusAttachment* bus, AJ_Message* msg, AJ_Status*msgStatus);

/**
 * Finish Producer - called when bus disconnects
 * @param bus
 */
void Producer_Finish(AJ_BusAttachment* bus);

#endif /* PRODUCERSAMPLE_H_ */
