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
#include "NotificationServiceImpl.h"
#include "NotificationSenderImpl.h"
#include "Transport.h"
#include "NotificationConstants.h"
#include <alljoyn/notification/NSLogger.h>

using namespace ajn;
using namespace std;
using namespace nsConsts;

NotificationServiceImpl* NotificationServiceImpl::s_Instance(0);

NotificationServiceImpl* NotificationServiceImpl::getInstance()
{
    if (!s_Instance)
        s_Instance = new NotificationServiceImpl();
    return s_Instance;
}

NotificationServiceImpl::NotificationServiceImpl() :
    TAG(TAG_NOTSERVICE)
{
    NSLogger*nsLogger = new NSLogger();
    setLogger(nsLogger);
}

NotificationServiceImpl::~NotificationServiceImpl()
{

}

bool NotificationServiceImpl::initBus(BusAttachment* bus)
{
    if (!bus) {
        if (logger) logger->warn(TAG, "Could not accept this BusAttachment, it is a null pointer");
        return false;
    }
    if (logger) logger->debug(TAG, "Receiving external bus");

    Transport* transport = Transport::getInstance();
    return transport->setBusAttachment(bus);
}

bool NotificationServiceImpl::initBus(string const& busAddress)
{
    if (logger) logger->debug(TAG, "Init bus based on address:" + busAddress);

    Transport* transport = Transport::getInstance();
    return transport->createBusAttachment(busAddress);
}

bool NotificationServiceImpl::initSend(NotificationSender& sender,
                                       string const& deviceId, string const& deviceName,
                                       string const& appIdHex, string const& appName)
{
    if (logger) logger->debug(TAG, "Init send with deviceId: " + deviceId +
                              ", deviceName: " + deviceName + ", appId: " + appIdHex + ", appName: " + appName);

    if (!deviceId.size() || !deviceName.size() || !appIdHex.size() || !appName.size()) {
        if (logger) logger->warn(TAG, "deviceId/deviceName/appId/appName can not be empty");
        return false;
    }

    Transport* transport = Transport::getInstance();
    if (!transport->startSenderTransport())
        return false;

    string appId;
    //appId = appIdHex;

    static const char* const chars = "0123456789ABCDEF";
    unsigned int i;
    appId.reserve(appIdHex.size() / 2);
    for (i = 0; i < appIdHex.size(); i += 2) {
        char c = appIdHex[i];
        const char* p = lower_bound(chars, chars + 16, c);

        char b = appIdHex[i + 1];
        const char* q = lower_bound(chars, chars + 16, b);

        appId.push_back(((p - chars) << 4) | (q - chars));
    }

    setData(sender, new NotificationSenderImpl(deviceId, deviceName, appId, appName));
    return true;
}

bool NotificationServiceImpl::initReceive(NotificationReceiver* notificationReceiver)
{
    if (!notificationReceiver) {
        if (logger) logger->warn(TAG, "Could not set NotificationReceiver to null pointer");
        return false;
    }

    if (logger) logger->debug(TAG, "Init receive");

    Transport* transport = Transport::getInstance();

    transport->setNotificationReceiver(notificationReceiver);

    if (!transport->startReceiverTransport()) {
        transport->setNotificationReceiver(0);
        return false;
    }

    return true;
}

void NotificationServiceImpl::stopSender()
{
    if (logger) logger->debug(TAG, "Stop Sender");
    Transport* transport = Transport::getInstance();
    transport->cleanupTransportProducer();
}

void NotificationServiceImpl::stopReceiver()
{
    if (logger) logger->debug(TAG, "Stop Receiver");
    Transport* transport = Transport::getInstance();
    transport->cleanupTransportConsumer();
}

void NotificationServiceImpl::shutdown()
{
    if (logger) logger->debug(TAG, "Shutdown");
    Transport* transport = Transport::getInstance();
    transport->cleanup();

    s_Instance = 0;
    delete this;
}

bool NotificationServiceImpl::disableSuperAgent()
{
    if (logger) logger->debug(TAG, "Disabling SuperAgent");
    Transport* transport = Transport::getInstance();
    return transport->disableSuperAgent();
}


BusAttachment* NotificationServiceImpl::getBusAttachment()
{
    if (logger) logger->debug(TAG, "In Get BusAttachment");
    Transport* transport = Transport::getInstance();
    return transport->getBusAttachment();
}

GenericLogger* NotificationServiceImpl::setLogger(GenericLogger* newLogger)
{
    GenericLogger* prevLogger = getLogger();
    Log::LogLevel prevLogLevel = getLogLevel();
    logger = newLogger;
    if (logger) {
        // set new logger's log level to that of previous logger
        setLogLevel(prevLogLevel);
        // reroute internal AJ logging to logger
        NSLogger::RegisterCallBack(logger);
    }
    return prevLogger;
}

GenericLogger* NotificationServiceImpl::getLogger()
{
    return logger;
}

Log::LogLevel NotificationServiceImpl::setLogLevel(Log::LogLevel newLogLevel)
{
    return logger ? logger->setLogLevel(newLogLevel) : NSLogger::getDefaultLogLevel();
}

Log::LogLevel NotificationServiceImpl::getLogLevel()
{
    return logger ? logger->getLogLevel() : NSLogger::getDefaultLogLevel();
}

