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

#include <algorithm>
#include <sstream>
#include "alljoyn/PasswordManager.h"
#include "alljoyn/notification/NotificationConstants.h"
#include "alljoyn/notification/NotificationService.h"
#include "alljoyn/notification/NotificationSender.h"
#include "alljoyn/notification/NSLogger.h"
#include "alljoyn/notification/Transport.h"

using namespace ajn;
using namespace services;
using namespace qcc;
using namespace nsConsts;

NotificationService* NotificationService::s_Instance(0);
uint16_t const NotificationService::NOTIFICATION_SERVICE_VERSION = 1;

NotificationService* NotificationService::getInstance()
{
    if (!s_Instance) {
        PasswordManager::SetCredentials("ALLJOYN_PIN_KEYX", "000000");
        s_Instance = new NotificationService();
    }
    return s_Instance;
}

NotificationService::NotificationService() :
    logger(0), TAG(TAG_NOTSERVICE)
{
    NSLogger*nsLogger = new NSLogger();
    setLogger(nsLogger);
}

NotificationService::~NotificationService()
{

}

uint16_t NotificationService::getVersion()
{
    return NOTIFICATION_SERVICE_VERSION;
}

NotificationSender* NotificationService::initSend(BusAttachment* bus, PropertyStore* store)
{
    if (!bus) {
        if (logger) logger->warn(TAG, "BusAttachment cannot be NULL");
        return NULL;
    }

    if (!store) {
        if (logger) logger->warn(TAG, "PropertyStore cannot be NULL");
        return NULL;
    }

    Transport* transport = Transport::getInstance();
    if (transport->startSenderTransport(bus) != ER_OK)
        return NULL;

    return new NotificationSender(store);
}

QStatus NotificationService::initReceive(ajn::BusAttachment* bus, NotificationReceiver* notificationReceiver)
{
    if (!bus) {
        if (logger) logger->warn(TAG, "BusAttachment cannot be NULL");
        return ER_BAD_ARG_1;
    }

    if (!notificationReceiver) {
        if (logger) logger->warn(TAG, "Could not set NotificationReceiver to null pointer");
        return ER_BAD_ARG_2;
    }

    if (logger) logger->debug(TAG, "Init receive");

    Transport* transport = Transport::getInstance();
    transport->setNotificationReceiver(notificationReceiver);

    QStatus status;
    if ((status = transport->startReceiverTransport(bus)) != ER_OK) {
        transport->setNotificationReceiver(0);
    }

    return status;
}

void NotificationService::shutdownSender()
{
    if (logger) logger->debug(TAG, "Stop Sender");
    Transport* transport = Transport::getInstance();
    transport->cleanupSenderTransport();
}

void NotificationService::shutdownReceiver()
{
    if (logger) logger->debug(TAG, "Stop Receiver");
    Transport* transport = Transport::getInstance();
    transport->cleanupReceiverTransport();
}

void NotificationService::shutdown()
{
    if (logger) logger->debug(TAG, "Shutdown");
    Transport* transport = Transport::getInstance();
    transport->cleanup();

    s_Instance = 0;
    delete this;
}

QStatus NotificationService::disableSuperAgent()
{
    if (logger) logger->debug(TAG, "Disabling SuperAgent");
    Transport* transport = Transport::getInstance();
    return transport->disableSuperAgent();
}


BusAttachment* NotificationService::getBusAttachment()
{
    if (logger) logger->debug(TAG, "In Get BusAttachment");
    Transport* transport = Transport::getInstance();
    return transport->getBusAttachment();
}

GenericLogger* NotificationService::setLogger(GenericLogger* newLogger)
{
    GenericLogger* prevLogger = getLogger();
    Log::LogLevel prevLogLevel = getLogLevel();
    logger = newLogger;
    if (logger) {
        setLogLevel(prevLogLevel);
        // reroute internal AJ logging to logger
        NSLogger::RegisterCallBack(logger);
    }
    return prevLogger;
}

GenericLogger* NotificationService::getLogger()
{
    return logger;
}

Log::LogLevel NotificationService::setLogLevel(Log::LogLevel newLogLevel)
{
    return logger ? logger->setLogLevel(newLogLevel) : NSLogger::getDefaultLogLevel();
}

Log::LogLevel NotificationService::getLogLevel()
{
    return logger ? logger->getLogLevel() : NSLogger::getDefaultLogLevel();
}

