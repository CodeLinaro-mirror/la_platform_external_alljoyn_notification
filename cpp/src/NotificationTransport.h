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

#include "alljoyn/BusAttachment.h"
#include "alljoyn/BusObject.h"
#include <alljoyn/InterfaceDescription.h>

#include <iostream>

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
    NotificationTransport(ajn::BusAttachment* bus, std::string const& servicePath,
                          QStatus& status, std::string const& interfaceName, std::string const& tag);

    /**
     * Destructor for NotificationTransport
     */
    virtual ~NotificationTransport() = 0;

  protected:

    /**
     * The pointer used to send signal/register Signal Handler
     */
    const ajn::InterfaceDescription::Member* m_SignalMethod;

    /**
     * Tag used for Logging
     */
    std::string TAG;
};

#endif /* NOTIFICATIONTRANSPORT_H_ */
