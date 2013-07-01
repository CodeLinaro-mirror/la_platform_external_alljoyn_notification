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

/**
 * The Notification that is sent over the network
 */
public class Notification {
	          
	/**
	 * version
	 */
	private int version;		
	
	/**
	 * Notification Id
	 */
	private int messageId;				
	
	/**
	 * Notification message type
	 */
	private NotificationMessageType messageType;	
	
	/**
	 * App name
	 */
	private String appName;		
	
	/**
	 * App Id
	 */
	private UUID appId;	
	
	/**
	 * Device name
	 */
	private String deviceName;		
	
	/**
	 * Device Id
	 */
	private String deviceId;	
			
	/**
	 * Sender Id - name of sending bus 
	 */
	private String sender;
	
	/**
	 * Map of customized array variable
	 */
	private Map<String, String> customAttributes;		
	
	/**
	 * list of NotificationText objects
	 */
	private List<NotificationText> text;			
	
	/**
	 * Rich notification icon URL
	 */
	private String richIconUrl;
	
	/**
	 * Rich notification content receiver
	 */
	private List<RichAudioUrl> richAudioUrl;
	
	/**
	 * Control Panel Service object path
	 */
	private String responseObjectPath;
	
	/**
	 * Constructor
	 * @param messageType The type the sent or received Notification
	 * @param text The list of text messages to be sent or received
	 */
	public Notification(NotificationMessageType messageType, List<NotificationText> text) throws NotificationServiceException {
		setMessageType(messageType);
		setText(text);
	}//Notification

	/**
	 * @see com.iskoot.ioe.ns.Notification#getVersion()
	 */
	public int getVersion() {
		return version;
	}

	/**
	 * @see com.iskoot.ioe.ns.Notification#getMessageType()
	 */
	public NotificationMessageType getMessageType() {
		return messageType;
	}

	/**
	 * @see com.iskoot.ioe.ns.Notification#getAppName()
	 */
	public String getAppName() {
		return appName;
	}

	/**
	 * @see com.iskoot.ioe.ns.Notification#getAppId()
	 */
	public UUID getAppId() {
		return appId;
	}
	
	/**
	 * @see com.iskoot.ioe.ns.Notification#getDeviceName()
	 */
	public String getDeviceName() {
		return deviceName;
	}

	/**
	 * @see com.iskoot.ioe.ns.Notification#getDeviceId()
	 */
	public String getDeviceId() {
		return deviceId;
	}

	/**
	 * @see com.iskoot.ioe.ns.Notification#getSenderBusName()
	 */
	public String getSenderBusName() {
		return sender;
	}
	
	/**
	 * @see com.iskoot.ioe.ns.Notification#getCustomAttributes()
	 */
	public Map<String, String> getCustomAttributes() {
		return customAttributes;
	}

	/**
	 * @see com.iskoot.ioe.ns.Notification#getText()
	 */
	public List<NotificationText> getText() {
		return text;
	}

	/**
	 * @see com.iskoot.ioe.ns.Notification#getMessageId()
	 */
	public int getMessageId() {
		return messageId;
	}

	/**
	 * @see com.iskoot.ioe.ns.Notification#getRichIconUrl()
	 */
	public String getRichIconUrl() {
		return richIconUrl;
	}
	
	/**
	 * @see com.iskoot.ioe.ns.Notification#getRichAudioUrl()
	 */
	public List<RichAudioUrl> getRichAudioUrl() {
		return richAudioUrl;
	}	
	
	/**
	 * @see com.iskoot.ioe.ns.Notification#getResponseObjectPath()
	 */
	public String getResponseObjectPath() {
		return responseObjectPath;
	}
	
	/**
	 * Set notification message type
	 * @param messageType
	 * @throws NotificationServiceException Is thrown if the message type is NULL
	 */
	public void setMessageType(NotificationMessageType messageType) throws NotificationServiceException {
		if ( messageType == null ) {
			throw new NotificationServiceException("MessageType must be set");
		}
		this.messageType = messageType;
	}//setMessageType
	
	/**
	 * Set customAttributes map
	 * @param customAttributes
	 */
	public void setCustomAttributes(Map<String, String> customAttributes) {
		this.customAttributes = customAttributes;
	}
	
	/**
	 * Set list of NotificationText
	 * @param text Is thrown if the text is NULL or is empty
	 */
	public void setText(List<NotificationText> text) throws NotificationServiceException {
		if ( text == null || text.size() == 0 ) {
			throw new NotificationServiceException("The text argument must be set and not to be an empty list");
		}
		this.text = text;
	}//setText

	/**
	 * Set richNotificationContainer
	 * @param richNotificationContainer
	 */
	public void setRichIconUrl(String richIconUrl) {
		this.richIconUrl = richIconUrl;
	}
	
	/**
	 * Set richNotificationContainer
	 * @param richNotificationContainer
	 */
	public void setRichAudioUrl(List<RichAudioUrl> richAudioUrl) {
		this.richAudioUrl = richAudioUrl;
	}

	/**
	 * Set Control Panel Service Object Path
	 * @param responseObjectPath
	 */
	public void setResponseObjectPath(String responseObjectPath) {
		this.responseObjectPath = responseObjectPath;
	}

	//=======================================//
	
	/**
	 * Set message signature version
	 * @param version
	 */
	void setVersion(int version) {
		this.version = version;
	}
		
	/**
	 * Set message Id
	 * @param messageId
	 */
	void setMessageId(int messageId) {
		this.messageId = messageId;
	}
	
	/**
	 * Set app name
	 * @param appName
	 */
	void setAppName(String appName) {
		this.appName = appName;
	}
	
	/**
	 * Set unique Id
	 * @param appId
	 */
	void setAppId(UUID appId) {
		this.appId = appId;
	}
	
	/**
	 * Set device name
	 * @param appName
	 */
	void setDeviceName(String deviceName) {
		this.deviceName = deviceName;
	}
	
	/**
	 * Set device Id
	 * @param deviceId
	 */
	void setDeviceId(String deviceId) {
		this.deviceId = deviceId;
	}
	
	/**
	 * Set sender Id
	 * @param sender
	 */
	void setSender(String sender) {
		this.sender = sender;
	}
	
}//NotificationImpl
