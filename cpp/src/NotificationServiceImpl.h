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

#ifndef NOTIFICATIONSERVICEIMPL_H_
#define NOTIFICATIONSERVICEIMPL_H_

#include <alljoyn/notification/NotificationService.h>
#include "NotificationSenderImpl.h"
#include <alljoyn/notification/GenericLogger.h>

class NotificationServiceImpl : public NotificationService {
  public:

    /**
     * Get Instance of NotificationServiceImpl - singleton implementation
     * @return instance
     */
    static NotificationServiceImpl* getInstance();

    /**
     * Destructor for NotificationServiceImpl
     */
    ~NotificationServiceImpl();

    /**
     * Set Bus to be used to the given busAttachment
     * @param bus to be used during execution
     * @return success/failure
     */
    bool initBus(ajn::BusAttachment* bus);

    /**
     * Create Bus to be used based on given busAddress
     * Bus will try to connect to that daemon
     * @param busAddress address to connect Bus to
     * @return success/failure
     */
    bool initBus(std::string const& busAddress);

    /**
     *  Initialize Producer side via Transport. Create and
     *  return NotificationSender.

     * @param sender      NotificationSender that will be initialized
     * @param deviceId    Device Id
     * @param deviceName  Device Name
     * @param appName     Application Name
     * @return success/failure
     */
    bool initSend(NotificationSender& sender, std::string const& deviceId, std::string const& deviceName,
                  std::string const& appId, std::string const& appName);

    /**
     * Initialize Consumer side via Transport.
     * Set NotificationReceiver to given receiver
     * @param notificationReceiver
     * @return success/failure
     */
    bool initReceive(NotificationReceiver* notificationReceiver);

    /**
     * Stops sender but leaves bus and other objects alive
     */
    void stopSender();

    /**
     * Stops receiving but leaves bus and other objects alive
     */
    void stopReceiver();

    /**
     * Cleanup and get ready for shutdown
     * @return success/failure
     */
    void shutdown();

    /**
     * Disabling superagent mode. Needs to be called before
     * starting receiver
     */
    bool disableSuperAgent();

    /**
     * Receive GenericLogger* to use for logging
     * @param logger Implementation of GenericLogger
     */
    GenericLogger* setLogger(GenericLogger* logger);

    /**
     * Get the currently-configured logger implementation
     * @return logger Implementation of GenericLogger
     */
    GenericLogger* getLogger();

    /**
     * Set log level filter for subsequent logging messages
     * @param newLogLevel enum value
     * @return logLevel enum value that was in effect prior to this change
     */
    Log::LogLevel setLogLevel(Log::LogLevel newLogLevel);

    /**
     * Get log level filter value currently in effect
     * @return logLevel enum value currently in effect
     */
    Log::LogLevel getLogLevel();

    /**
     * Virtual method to get the busAttachment used in the service.
     */
    virtual ajn::BusAttachment* getBusAttachment();

  private:

    /**
     * Default constructor for NotificationServiceImpl
     * Private to allow for singleton implementation
     */
    NotificationServiceImpl();

    /**
     * instance variable - NotificationServiceImpl is a singleton
     */
    static NotificationServiceImpl* s_Instance;

    /**
     * Tag for logging
     */
    std::string TAG;
};

#endif /* NOTIFICATIONSERVICEIMPL_H_ */
