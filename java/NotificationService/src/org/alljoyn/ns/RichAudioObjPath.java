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

package org.alljoyn.ns;


/**
 * RichNotificationAudioObjPath. Creates object of the RichNotificationAudioObjPath class
 */
public class RichAudioObjPath {

	/**
	 * Reference to language string <br>
	 * The language must comply IETF standard 
	 */
	private String language;
	
	/**
	 * RichNotification Audio objPath
	 */
	private String objPath;
	
	/**
	 * Constructor
	 */
	public RichAudioObjPath() {}
	
	/**
	 * Constructor
	 * @param language - The language must comply IETF standard 
	 * @param objPath - rich notification audio objPath
	 * @throws NotificationServiceException Thrown if language is null object path is null or empty
	 */
	public RichAudioObjPath(String language, String objPath) throws NotificationServiceException {
		setLanguage(language);
		setObjPath(objPath);
	}

	/**
	 * @return String Returns audio object path language. The language must comply IETF standard 
	 */
	public String getLanguage() {
		return language;
	}
	
	/**
	 * Set the language
	 * @param language The language must comply IETF standard 
	 * @throws NotificationServiceException Thrown if language is null
	 */
	public void setLanguage(String language) throws NotificationServiceException {
		if (language == null || language.length() == 0 ) {
			throw new NotificationServiceException("Language is undefined");
		}
		this.language = language;
	}//setLanguage
	
	/**
	 * @return the rich notification audio object path
	 */
	public String getObjPath(){
		return objPath;
	}
	
	/**
	 * Set the notification objPath
	 * @param objPath the notification audio object path
	 * @throws NotificationServiceException Thrown if object ath is null or is empty
	 */
	public void setObjPath(String objPath) throws NotificationServiceException {
		if ( objPath == null || objPath.length() == 0 ) {
			throw new NotificationServiceException("audio object path is undefined");
		}
		this.objPath = objPath;
	}//setObjPath
	
	
}//RichNotificationAudioObjPath

