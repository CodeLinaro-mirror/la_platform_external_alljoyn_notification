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

#ifndef NOTIFICATIONSERVICE_H_
#define NOTIFICATIONSERVICE_H_

#include <iostream>
#include "alljoyn/BusAttachment.h"
#include "GenericLogger.h"
#include "NotificationReceiver.h"
#include "NotificationSender.h"

class NotificationService {
  public:

    /**
     * Default constructor for NotificationService
     */
    NotificationService();

    /**
     * Destructor for NotificationService
     */
    virtual ~NotificationService() { };

    /**
     * Set Bus to be used to the given busAttachment
     * @param bus to be used during execution
     * @return success/failure
     */
    virtual bool initBus(ajn::BusAttachment* bus) = 0;

    /**
     * Create Bus to be used based on given busAddress
     * Bus will try to connect to that daemon
     * @param busAddress address to connect Bus to
     * @return success/failure
     */
    virtual bool initBus(std::string const& busAddress) = 0;

    /**
     *  Initialize Producer side via Transport. Create and
     *  return NotificationSender.

     * @param sender      NotificationSender that will be initialized
     * @param deviceId    device Id
     * @param deviceName  device Name
     * @param appId		  app Id
     * @param appName     app Name
     * @return success/failure
     */
    virtual bool initSend(NotificationSender& sender,
                          std::string const& deviceId,
                          std::string const& deviceName,
                          std::string const& appId,
                          std::string const& appName) = 0;

    /**
     * Initialize Consumer side via Transport.
     * Set NotificationReceiver to given receiver
     * @param notificationReceiver
     * @return success/failure
     */
    virtual bool initReceive(NotificationReceiver* notificationReceiver) = 0;

    /**
     * Stops sender but leaves bus and other objects alive
     */
    virtual void stopSender() = 0;

    /**
     * Stops receiving but leaves bus and other objects alive
     */
    virtual void stopReceiver() = 0;

    /**
     * Cleanup and get ready for shutdown
     * Should only be called if app is done using library
     * @return success/failure
     */
    virtual void shutdown() = 0;

    /**
     * Disabling superagent mode. Needs to be called before
     * starting receiver
     */
    virtual bool disableSuperAgent() = 0;

    /**
     * Receive GenericLogger* to use for logging
     * @param logger Implementation of GenericLogger
     */
    virtual GenericLogger* setLogger(GenericLogger* logger) = 0;

    /**
     * Version of the API
     */
    static unsigned short int const PROTO_VERSION;

    /**
     * Logger that is used in library
     */
    GenericLogger* logger;

    /**
     * Virtual method to get the currently-configured logger implementation
     * @return logger Implementation of GenericLogger
     */
    virtual GenericLogger* getLogger() = 0;

    /**
     * Virtual method to set log level filter for subsequent logging messages
     * @param newLogLevel enum value
     * @return logLevel enum value that was in effect prior to this change
     */
    virtual Log::LogLevel setLogLevel(Log::LogLevel logLevel) = 0;

    /**
     * Virtual method to get log level filter value currently in effect
     * @return logLevel enum value currently in effect
     */
    virtual Log::LogLevel getLogLevel() = 0;

    /**
     * Virtual method to get the busAttachment used in the service.
     */
    virtual ajn::BusAttachment* getBusAttachment() = 0;

  protected:

    /**
     * sets the Data for the NotificationSender to the _NotificationSender provided
     * @param sender NotificationSender object to initialize
     * @param senderInst Instance to intialize it with
     */
    void setData(NotificationSender& sender, _NotificationSender* senderInst);
};

#endif /* NOTIFICATIONSERVICE_H_ */
