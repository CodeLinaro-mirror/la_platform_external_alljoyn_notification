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

#ifndef NOTIFICATIONENUMS_H_
#define NOTIFICATIONENUMS_H_

#include <iostream>

/**
 * Enum to describe Transport Type
 */
enum TransportType {
    SENDER = 1,       //!< SENDER   - Transport sending the message
    RECEIVER = 2      //!< RECEIVER - Transport receiving the message
};


/**
 * Enum to describe the Rich Notification Type
 */
/*
   enum RichNotificationType
   {
        ICON = 1,                 //!< ICON - Icon Rich Notification
        AUDIO =2                  //!< AUDIO - Audio Rich Notification
   };
 */

/**
 * Enum to describe Message type levels
 */
enum NotificationMessageType {
    EMERGENCY = 0,            //!< EMERGENCY - Urgent Message
    WARNING = 1,              //!< WARNING  - Warning Message
    INFO = 2,                     //!< INFO - Informational Message
    MESSAGE_TYPE_CNT = 3,     //!< MESSAGE_TYPE_CNT  - Number of Message Types Defined
    UNSET = 4                 //!< UNSET  - No message Type set - used for testing
};

class MessageTypeUtil {
  public:

    /**
     * Get MessageType String back based on int received
     * @param MessageType
     * @return String that represents MessageType Enum
     */
    static std::string const& getMessageTypeString(int messageType);

    /**
     * Get MessageType int and convert to enum
     * To prevent ugly casting in many places
     * @param MessageType to convert
     * @return Enum MessageType
     */
    static NotificationMessageType getMessageType(int messageType);

    /**
     * Get the number of MessageType
     * Same as using enum MESSAGE_TYPE_CNT
     * @return amount of MessageType defined
     */
    static int getNumMessageTypes();

    /**
     * Get MediaType String back based on int received
     * @param MediaType
     * @return String that represents MediaType Enum
     */
    static std::string const& getMediaTypeString(int mediaType);

  private:

    /**
     * Array that holds message type strings
     */
    static const std::string MESSAGE_TYPE_STRINGS[];

    /**
     * Array that holds media type strings
     */
    static const std::string MEDIA_TYPE_STRINGS[];

    /**
     * private Constructor
     */
    MessageTypeUtil() { };
};

#endif /* NOTIFICATIONENUMS_H_ */

