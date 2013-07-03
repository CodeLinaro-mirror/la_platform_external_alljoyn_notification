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

#include <iostream>

class NotificationText {
  public:

    /**
     * Constructor for NotificationText
     * @param language Language of Notification
     * @param text     Text of Notification
     */
    NotificationText(std::string const& language, std::string const& text);

    /**
     * Destructor for NotificationText
     */
    ~NotificationText() { };

    /**
     * Set Language for Notification
     * @param language
     */
    void setLanguage(std::string const& language);

    /**
     * Get Language for Notification
     * @return language
     */
    std::string const& getLanguage() const;

    /**
     * Set Text for Notification
     * @param text
     */
    void setText(std::string const& text);

    /**
     * Get Text for Notification
     * @return text
     */
    std::string const& getText() const;
  private:

    /**
     * Notification Language
     */
    //std::locale m_Locale;

    /**
     * Notification Local String
     */
    std::string m_LocaleString;

    /**
     * Notification Text
     */
    std::string m_Text;
};

//std::locale mLanguage;
//void setLanguage(std::locale const& language);
//std::locale const& getLanguage() const;

#endif /* NOTIFICATIONTEXT_H_ */
