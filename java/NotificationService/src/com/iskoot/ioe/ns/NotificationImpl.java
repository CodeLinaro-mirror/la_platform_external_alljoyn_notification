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
 * NotificationImpl. Creates object of the NotificationImpl class
 */
class NotificationImpl implements Notification{
	          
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
	 */
	public NotificationImpl() {}
	
	/**
	 * Constructor
	 * NotificationImpl object 
	 * @param version message signature version
	 * @param msgId Notification Id
	 * @param messageType Notification message type
	 * @param deviceName device name
	 * @param deviceId device Id
	 * @param sender bus attachment unique id
	 * @param appName app name
	 * @param appId app Id	 
	 * @param customAttributes map of customized array variables
	 * @param text list of NotificationText objects
	 */
	public NotificationImpl(int version, int msgId, NotificationMessageType messageType, String deviceName, String deviceId, String sender, String appName, UUID appId, Map<String, String> customAttributes, List<NotificationText> text){
		this.version	      =  version;
		this.messageId	          =	 msgId;
		this.messageType	  =	 messageType;
		this.deviceName       =  deviceName;
		this.deviceId         =  deviceId;
		this.sender           =  sender;
		this.appName	      =	 appName;
		this.appId		      =	 appId;
		this.customAttributes =  customAttributes;
		this.text			  =	 text;
	}
	
	/**
	 * @see com.iskoot.ioe.ns.Notification#getVersion()
	 */
	@Override
	public int getVersion() {
		return version;
	}

	/**
	 * @see com.iskoot.ioe.ns.Notification#getMessageType()
	 */
	@Override
	public NotificationMessageType getMessageType() {
		return messageType;
	}

	/**
	 * @see com.iskoot.ioe.ns.Notification#getAppName()
	 */
	@Override
	public String getAppName() {
		return appName;
	}

	/**
	 * @see com.iskoot.ioe.ns.Notification#getAppId()
	 */
	@Override
	public UUID getAppId() {
		return appId;
	}
	
	/**
	 * @see com.iskoot.ioe.ns.Notification#getDeviceName()
	 */
	@Override
	public String getDeviceName() {
		return deviceName;
	}

	/**
	 * @see com.iskoot.ioe.ns.Notification#getDeviceId()
	 */
	@Override
	public String getDeviceId() {
		return deviceId;
	}

	/**
	 * @see com.iskoot.ioe.ns.Notification#getSenderBusName()
	 */
	@Override
	public String getSenderBusName() {
		return sender;
	}
	
	/**
	 * @see com.iskoot.ioe.ns.Notification#getCustomAttributes()
	 */
	@Override
	public Map<String, String> getCustomAttributes() {
		return customAttributes;
	}

	/**
	 * @see com.iskoot.ioe.ns.Notification#getText()
	 */
	@Override
	public List<NotificationText> getText() {
		return text;
	}

	/**
	 * @see com.iskoot.ioe.ns.Notification#getMessageId()
	 */
	@Override
	public int getMessageId() {
		return messageId;
	}

	/**
	 * @see com.iskoot.ioe.ns.Notification#getRichIconUrl()
	 */
	@Override
	public String getRichIconUrl() {
		return richIconUrl;
	}
	
	/**
	 * @see com.iskoot.ioe.ns.Notification#getRichAudioUrl()
	 */
	@Override
	public List<RichAudioUrl> getRichAudioUrl() {
		return richAudioUrl;
	}	
	
	/**
	 * @see com.iskoot.ioe.ns.Notification#getResponseObjectPath()
	 */
	@Override
	public String getResponseObjectPath() {
		return responseObjectPath;
	}
	
	/**
	 * Set message signature version
	 * @param version
	 */
	public void setVersion(int version) {
		this.version = version;
	}
	
	/**
	 * Set message Id
	 * @param messageId
	 */
	public void setMessageId(int messageId) {
		this.messageId = messageId;
	}
	
	/**
	 * Set notification message type
	 * @param messageType
	 */
	public void setMessageType(NotificationMessageType messageType) {
		this.messageType = messageType;
	}
	
	/**
	 * Set app name
	 * @param appName
	 */
	public void setAppName(String appName) {
		this.appName = appName;
	}
	
	/**
	 * Set unique Id
	 * @param appId
	 */
	public void setAppId(UUID appId) {
		this.appId = appId;
	}
	
	/**
	 * Set device name
	 * @param appName
	 */
	public void setDeviceName(String deviceName) {
		this.deviceName = deviceName;
	}
	
	/**
	 * Set device Id
	 * @param deviceId
	 */
	public void setDeviceId(String deviceId) {
		this.deviceId = deviceId;
	}
	
	/**
	 * Set sender Id
	 * @param sender
	 */
	public void setSender(String sender) {
		this.sender = sender;
	}
	
	/**
	 * Set customAttributes map
	 * @param customAttributes
	 */
	public void setCustomAttributes(Map<String, String> customAttributes) {
		this.customAttributes = customAttributes;
	}
	
	/**
	 * Set list of NotificationText
	 * @param text
	 */
	public void setText(List<NotificationText> text) {
		this.text = text;
	}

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

}//NotificationImpl
