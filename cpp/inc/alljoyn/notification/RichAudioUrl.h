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

#ifndef RICHAUDIOURL_H_
#define RICHAUDIOURL_H_

#include <iostream>

class RichAudioUrl {
  public:

    /**
     * Constructor for RichAudioUrl
     * @param language Language of Audio Content
     * @param text     Text of Audio Content
     */
    RichAudioUrl(std::string const& language, std::string const& url);

    /**
     * Destructor for RichAudioUrl
     */
    ~RichAudioUrl() { };

    /**
     * Set Language for Audio Content
     * @param language
     */
    void setLanguage(std::string const& language);

    /**
     * Get Language for Audio Content
     * @return language
     */
    std::string const& getLanguage() const;

    /**
     * Set URL for Audio Content
     * @param url
     */
    void setUrl(std::string const& url);

    /**
     * Get URL for Audio Content
     * @return url
     */
    std::string const& getUrl() const;
  private:

    /**
     * Audio Content Local String
     */
    std::string m_LocaleString;

    /**
     * Audio Content URL
     */
    std::string m_Url;
};

#endif /* RICHAUDIOURL_H_ */
