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

package com.iskoot.ioe.ns;

import java.util.List;
import java.util.Map;
import java.util.UUID;

/* 
 * An interface to be implemented by all the Notification dependent classes
 */
public interface Notification {

	/**
	 * Returns the message signature version
	 * @return
	 */
	public int getVersion();
	
	/**
	 * Returns the notification ID
	 * @return
	 */
	public int getMessageId();
	
	/**
	 * Returns the message type
	 * @return
	 */
	public NotificationMessageType getMessageType();
	
	/**
	 * Returns the app Name
	 * @return
	 */
	public String getAppName();
	
	/**
	 * Returns the app ID
	 * @return
	 */
	public UUID getAppId();
	
	/**
	 * Returns the device Name
	 * @return
	 */
	public String getDeviceName();
	
	/**
	 * Returns the device ID
	 * @return
	 */
	public String getDeviceId();
	
	/**
	 * Returns the sender ID
	 * @return
	 */
	public String getSenderBusName();
	
	/**
	 * Returns the rich notification icon URL if it was sent with the Notification.
	 * @return
	 */
	public String getRichIconUrl();
	
	/**
	 * Returns the rich notification audio URL if it was sent with the Notification.
	 * @return
	 */
	public List<RichAudioUrl> getRichAudioUrl();
	
	/**
	 * Returns a map of customized array variables
	 * @return
	 */
	public Map<String, String> getCustomAttributes();
	
	/**
	 * Returns a list of NotificationText objects
	 * @return
	 */
	public List<NotificationText> getText();
	
	/**
	 * Returns the Control Panel Service object path if it was sent with the Notification.
	 * @return
	 */
	public String getResponseObjectPath();
	
}//Notification
