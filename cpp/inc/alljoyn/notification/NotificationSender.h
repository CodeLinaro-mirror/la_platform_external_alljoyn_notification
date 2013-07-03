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

#ifndef NOTIFICATIONSENDER_H_
#define NOTIFICATIONSENDER_H_

#include <iostream>
#include <vector>
#include <map>
#include "NotificationEnums.h"
#include "NotificationText.h"
#include "RichAudioUrl.h"

//forwards declarations
class NotificationSender;
class NotificationService;

/**
 * A managed Sender Class to allow for reference counting and prevent memory leaks
 */
class _NotificationSender {
  public:

    //To allow NotificationSender to increase the count
    friend class NotificationSender;

    /**
     * Default constructor for NotificationSender
     */
    _NotificationSender();

    /**
     * Destructor for NotificationSender
     */
    virtual ~_NotificationSender() { };

    /**
     * Send notification
     * @param messageType       MessageType of message
     * @param notificationText  vector of Notifications
     * @param customAttributes     map of custom Key Value data
     * @param ttl               time to live - time message stays on bus. Defaults to forever
     * @param richNotification  Container for Rich Notification
     * @return success/failure
     */
    virtual bool send(NotificationMessageType messageType,
                      std::vector<NotificationText> const& notificationText,
                      std::map<std::string, std::string>& customAttributes,
                      unsigned short int ttl,
                      std::vector<RichAudioUrl> const& richAudioUrl,
                      std::string const& richIconUrl, std::string const& cpsObjectPath) = 0;

    /**
     * Delete last message that was sent with given MessageType
     * @param messageType MessageType of message to be deleted
     * @return success/failure
     */
    virtual bool deleteLastMsg(NotificationMessageType messageType) = 0;

  private:

    /**
     * Counter to allow for reference counting
     */
    int m_Count;
};

/**
 * The Manager class. Holds pointer to NotificationSender
 * and deals with the reference counting logic
 */
class NotificationSender {
    //friend class to allow NotificationService to call setData
    friend class NotificationService;

  public:

    /**
     * Default constructor
     */
    NotificationSender();

    /**
     * Copy constructor
     * @param ptr NotificationSend to copy from
     */
    NotificationSender(NotificationSender const& ptr);

    /**
     * Default Destructor
     */
    ~NotificationSender();

    /**
     * overloads the * operator
     * @return reference to the _NotificationSender object
     */
    _NotificationSender& operator*();

    /**
     * Overloads the -> operator
     * @return pointer to _NotificationSender object
     */
    _NotificationSender* operator->();

  private:

    /**
     * set the _NotificationSender value
     * @param sender
     */
    void setData(_NotificationSender* sender);

    /**
     * Pointer to NotificationSender
     */
    _NotificationSender*  m_Sender;
};

#endif /* NOTIFICATIONSENDER_H_ */

