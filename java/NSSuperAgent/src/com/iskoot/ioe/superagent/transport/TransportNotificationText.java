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

package com.iskoot.ioe.superagent.transport;

import org.alljoyn.bus.annotation.Position;

/**
 * The utility class used to wrap NotificationText object into format of TransportNotificationText that 
 * is sent over AJ network
 */
public class TransportNotificationText {
	
	/**
	 * Text language
	 */
	@Position(0)
	public String language;
	
	/**
	 * Message text
	 */
	@Position(1)
	public String text;

	/**
	 * Constructor
	 */
	public TransportNotificationText() {}
	
	/**
	 * Constructor
	 * @param language
	 * @param text
	 */
	public TransportNotificationText(String language, String text) {
		this.language = language;
		this.text     = text;
	}

	/**
	 * Creates object of TransportNotificationText from NotificationText object
	 * @param notifText reference to NotificationText object
	 * @return TransportNotificationText
	 */
	public static TransportNotificationText buildInstance(NotificationText notifText) {
		TransportNotificationText trNotTxt = new TransportNotificationText(notifText.getLanguage(),
		     															   notifText.getText()
		);
		return trNotTxt;
	}//buildInstance

}
