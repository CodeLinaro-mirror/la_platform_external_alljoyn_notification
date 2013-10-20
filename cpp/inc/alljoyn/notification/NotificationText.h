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

#ifndef NOTIFICATIONTEXT_H_
#define NOTIFICATIONTEXT_H_

#include <qcc/String.h>

namespace ajn {
namespace services {

/**
 * Class NotificationText is used to represent the actual text message of the notification
 * Made up of language and text values
 */
class NotificationText {

  public:

    /**
     * Constructor for NotificationText
     * @param language Language of Notification
     * @param text     Text of Notification
     */
    NotificationText(qcc::String const& language, qcc::String const& text);

    /**
     * Destructor for NotificationText
     */
    ~NotificationText() { };

    /**
     * Set Language for Notification
     * @param language
     */
    void setLanguage(qcc::String const& language);

    /**
     * Get Language for Notification
     * @return language
     */
    qcc::String const& getLanguage() const;

    /**
     * Set Text for Notification
     * @param text
     */
    void setText(qcc::String const& text);

    /**
     * Get Text for Notification
     * @return text
     */
    qcc::String const& getText() const;

  private:

    /**
     * Notification Language
     */
    qcc::String m_Language;

    /**
     * Notification Text
     */
    qcc::String m_Text;
};
} //namespace services
} //namespace ajn

#endif /* NOTIFICATIONTEXT_H_ */
