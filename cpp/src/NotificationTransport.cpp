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

#include "NotificationTransport.h"
#include "NotificationConstants.h"
//#include <alljoyn/notification/NotificationService.h>
#include "NotificationServiceImpl.h"

using namespace nsConsts;
using namespace ajn;
using namespace std;

/**
 * Create BusObject using the servicePath.
 * Add/Retrieve the interface to/from the bus
 *
 * @param bus
 * @param servicePath
 * @param status
 * @param tag
 */

NotificationTransport::~NotificationTransport()
{

}

NotificationTransport::NotificationTransport(ajn::BusAttachment* bus,
                                             std::string const& servicePath, QStatus& status, string const& interfaceName, string const& tag) :
    BusObject(servicePath.c_str()), m_SignalMethod(0), TAG(tag)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();
    // Create the interface, if it already exists just retrieve it
    // To Do: should the interface be created somewhere else since we now have to worry about the super agent?
    // Maybe keep a const file for each busObject and then create the interface inside each busObject's constructor

    InterfaceDescription* intf = NULL;

    status = bus->CreateInterface(interfaceName.c_str(), intf);

    if (status == ER_OK) {
        if (0 == interfaceName.compare(AJ_ANNOUNCE_INTERFACE_NAME)) {
            //To Do: Does the announce need to define the signature and parameter names?
            intf->AddSignal(AJ_ANNOUNCE_SIGNAL_METHOD.c_str(), AJ_ANNOUNCE_PARAMS.c_str(),
                            AJ_ANNOUNCE_PARAM_NAMES.c_str(), 0);
        } else {
            intf->AddSignal(AJ_SIGNAL_METHOD.c_str(), AJ_NOTIFY_PARAMS.c_str(),
                            AJ_NOTIFY_PARAM_NAMES.c_str(), 0);

            /*if (0 == interfaceName.compare(AJ_SA_INTERFACE_NAME.c_str()))
               {
               intf->AddSignal(AJ_ANNOUNCE_SIGNAL_METHOD.c_str(), 0,
                            AJ_ANNOUNCE_PARAM_NAMES.c_str(), 0, 0);
               }*/
        }

        intf->Activate();
    } else if (status == ER_BUS_IFACE_ALREADY_EXISTS) {
        intf = (InterfaceDescription*) bus->GetInterface(interfaceName.c_str());
    } else {
        if (logger)
            logger->warn(TAG, "Could not create interface");
        return;
    }

    // Add the interface to the BusObject
    status = AddInterface(*intf);

    if (status != ER_OK) {
        if (logger)
            logger->debug(TAG, "Created/retrieved interface successfully");
        return;
    }

    // Get the signal method for future use
    if (0 == interfaceName.compare(AJ_ANNOUNCE_INTERFACE_NAME)) {
        m_SignalMethod = intf->GetMember(AJ_ANNOUNCE_SIGNAL_METHOD.c_str());
        return;
    }
    m_SignalMethod = intf->GetMember(AJ_SIGNAL_METHOD.c_str());
}
