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

#include <qcc/String.h>

namespace ajn {
namespace services {

/**
 * Class to store RichAudio urls, a url per language
 */
class RichAudioUrl {

  public:

    /**
     * Constructor for RichAudioUrl
     * @param language Language of Audio Content
     * @param text     Text of Audio Content
     */
    RichAudioUrl(qcc::String const& language, qcc::String const& url);

    /**
     * Destructor for RichAudioUrl
     */
    ~RichAudioUrl() { };

    /**
     * Set Language for Audio Content
     * @param language
     */
    void setLanguage(qcc::String const& language);

    /**
     * Get Language for Audio Content
     * @return language
     */
    qcc::String const& getLanguage() const;

    /**
     * Set URL for Audio Content
     * @param url
     */
    void setUrl(qcc::String const& url);

    /**
     * Get URL for Audio Content
     * @return url
     */
    qcc::String const& getUrl() const;
  private:

    /**
     * Audio Content Language String
     */
    qcc::String m_Language;

    /**
     * Audio Content URL
     */
    qcc::String m_Url;
};
} //namespace services
} //namespace ajn

#endif /* RICHAUDIOURL_H_ */
