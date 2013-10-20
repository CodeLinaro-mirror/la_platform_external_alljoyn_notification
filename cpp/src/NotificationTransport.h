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

#ifndef NOTIFICATIONTRANSPORT_H_
#define NOTIFICATIONTRANSPORT_H_

#include <alljoyn/BusAttachment.h>
#include <alljoyn/BusObject.h>
#include <alljoyn/InterfaceDescription.h>

namespace ajn {
namespace services {

/**
 * A class implementing the BusObject used to create the Notification interface
 * and register it on the bus
 */
class NotificationTransport : public ajn::BusObject {
  public:

    /**
     * Constructor for NotificationTransport. Creates Interface and prepares
     * infrastructure to be able to send Signal
     * @param bus         - BusAttachment that is used
     * @param servicePath - servicePath of BusObject
     * @param status      - success/failure
     * @param tag         - Tag used for logging
     */
    NotificationTransport(ajn::BusAttachment* bus, qcc::String const& servicePath,
                          QStatus& status, qcc::String const& interfaceName, qcc::String const& tag);

    /**
     * Destructor for NotificationTransport
     */
    virtual ~NotificationTransport() = 0;

    /**
     * Callback for GetProperty
     * @param ifcName
     * @param propName
     * @param val
     * @return
     */
    QStatus Get(const char* ifcName, const char* propName, ajn::MsgArg& val);

    /**
     * Callback for SetProperty
     * @param ifcName
     * @param propName
     * @param val
     * @return
     */
    QStatus Set(const char* ifcName, const char* propName, ajn::MsgArg& val);

  protected:

    /**
     * The pointer used to send signal/register Signal Handler
     */
    const ajn::InterfaceDescription::Member* m_SignalMethod;

    /**
     * Tag used for Logging
     */
    qcc::String TAG;
};
} //namespace services
} //namespace ajn

#endif /* NOTIFICATIONTRANSPORT_H_ */
