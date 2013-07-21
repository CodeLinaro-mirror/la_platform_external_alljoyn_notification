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

#include <iostream>
#include <sstream>
#include <signal.h>

#include <alljoyn/notification/NotificationService.h>

#include "../../src/Transport.h"

#include "../common/SampleLogger.h"
#include "../common/NotificationServiceSampleUtil.h"
#include "../common/PropertyStoreImpl.h"

#include "SuperAgentReceiver.h"


#define APP_NAME "superagent"
#define APP_ID "2826752ae35c416a82bcef272c55eace"
#define DEVICE_ID "superAgentDeviceID"
#define DEVICE_NAME "superAgentDeviceName"
#define SERVICE_PORT 900

using namespace ajn;
using namespace services;
using namespace nsConsts;

NotificationService* conService = 0;
SuperAgentReceiver* Receiver = 0;
SampleLogger* myLogger = 0;
GenericLogger* origLogger = 0;
ajn::BusAttachment* busAttachment = 0;
PropertyStoreImpl* propertyStoreImpl = 0;
NotificationBusListener* notificationBusListener = 0;

static const qcc::String AJ_TYPE_ERROR_MATCH = "type='error'";

void signal_callback_handler(int32_t signum)
{
    // Alljoyn may try and print other log messages even after shutdown
    // We do not want them to try and call our logger callback
    if (origLogger)
        conService->setLogger(origLogger);
    // clean up
    NotificationServiceSampleUtil::aboutServiceDestroy(busAttachment, notificationBusListener);
    if (propertyStoreImpl)
        delete (propertyStoreImpl);
    if (notificationBusListener)
    	delete notificationBusListener;
    if (conService)
        conService->shutdown();
    if (Receiver)
        delete Receiver;
    if (myLogger)
        delete myLogger;
    if (busAttachment)
        delete busAttachment;

    std::cout << "Goodbye!" << std::endl;

    exit(signum);
}

int32_t main()
{
    std::string listOfApps;
    QStatus status = ER_OK;

    // Allow CTRL+C to end application
    signal(SIGINT, signal_callback_handler);

    std::cout << "Begin SuperAgent Application. (Press CTRL+C to end application)" << std::endl;
    std::cout << "Enter in a list of application app names (separated by ';') you would like to pass on notifications." << std::endl;
    std::cout << "Empty list means all applications." << std::endl;
    getline(std::cin, listOfApps);

    // Initialize Service object and send it Notification Receiver object
    conService = NotificationService::getInstance();

    myLogger = new SampleLogger();
    origLogger = conService->getLogger();
    conService->setLogger(myLogger);
    conService->setLogLevel(Log::LEVEL_DEBUG);
    conService->disableSuperAgent();

    busAttachment = NotificationServiceSampleUtil::prepareBusAttachment(conService->getLogger());
    if (busAttachment == NULL) {
        std::cout << "Could not initialize BusAttachment." << std::endl;
        return 1;
    }

    propertyStoreImpl = NotificationServiceSampleUtil::preparePropertyStore(APP_ID, APP_NAME, DEVICE_ID, DEVICE_NAME);
    notificationBusListener = new NotificationBusListener();
    status = NotificationServiceSampleUtil::prepareAboutService(busAttachment, propertyStoreImpl,
    		notificationBusListener, SERVICE_PORT);
    if (status != ER_OK) {
        std::cout << "Could not register bus object." << std::endl;
        return 1;
    }

    //start the superAgent
    Transport* transport = Transport::getInstance();
    transport->startSenderTransport(busAttachment, true);

    Receiver = new SuperAgentReceiver();

    // Set the list of applications this receiver should receive notifications from
    Receiver->setApplications(listOfApps.c_str());

    if (conService->initReceive(busAttachment, Receiver) != ER_OK) {
        std::cout << "Could not initialize receiver." << std::endl;
        return 1;
    }

    status = NotificationServiceSampleUtil::addSessionlessMatch(busAttachment);
    if (status != ER_OK) {
        std::cout << "Could not add sessionless match." << std::endl;
        return 1;
    }

    status = NotificationServiceSampleUtil::aboutServiceAnnounce();
    if (status != ER_OK) {
        std::cout << "Could not announce." << std::endl;
        return 1;
    }

    std::cout << "Waiting for notifications." << std::endl;

    while (1) {
        sleep(1);
    }

    return 0;
}
