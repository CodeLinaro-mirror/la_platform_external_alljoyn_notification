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

import com.iskoot.ioe.ns.commons.GenericLogger;
import com.iskoot.ioe.ns.commons.NativePlatform;
import com.iskoot.ioe.ns.commons.NativePlatformFactory;
import com.iskoot.ioe.ns.commons.NativePlatformFactoryException;

/** 
 * NotificationSenderImpl. Creates object of the NotificationSenderImpl class
 */
class NotificationSenderImpl implements NotificationSender {
	private static final String TAG = "ioe" + NotificationSenderImpl.class.getSimpleName();
	
	/**
	 * The TTL low limit in seconds  
	 */
	private static final int MESSAGE_TTL_LL = 30;
	
	/**
	 * The TTL upper limit in seconds
	 */
	private static final int MESSAGE_TTL_UL = 43200;
	
	/**
	 * App Id
	 */
	private byte[] appId;
	
	/**
	 * App Name
	 */
	private String appName;
	
	/**
	 * Device Id
	 */
	private String deviceId;
	
	/**
	 * Device Name
	 */
	private String deviceName;	
	
	/**
	 * Reference to native platform object
	 */
	private NativePlatform nativePlatform;
	
	/**
	 * Constructor
	 * @param deviceId Device Id
	 * @param deviceName DeviceName
	 * @param appId App Id
	 * @param appName App name  
	 * @throws NotificationServiceException 
	 */
	public NotificationSenderImpl(String deviceId, String deviceName, UUID appId, String appName) throws NotificationServiceException  {
		this.deviceId   = deviceId;
		this.deviceName = deviceName;
		this.appId      = uuidToByteArray(appId); //convert string received to a byte[]
		this.appName    = appName;	
		
		try {
			nativePlatform       = NativePlatformFactory.getPlatformObject();
			GenericLogger logger = nativePlatform.getNativeLogger();
			logger.info(TAG,  "Notification Sender created");
		} catch (NativePlatformFactoryException npfe) {
			throw new NotificationServiceException("Failed to create Notification Service: " + npfe.getMessage());
		}
	}

	/**
	 * @see com.iskoot.ioe.ns.NotificationSender#send()
	 */
	@Override
	public void send(Notification notification, int ttl) throws NotificationServiceException {
		GenericLogger logger = nativePlatform.getNativeLogger();
		
		if ( ttl < MESSAGE_TTL_LL || ttl > MESSAGE_TTL_UL ) {
			logger.error(TAG, "The allowed TTL range is between '" + MESSAGE_TTL_LL + "' and '" + MESSAGE_TTL_UL + "'");
			throw new NotificationServiceException("The allowed TTL range is between '" + MESSAGE_TTL_LL + "' and '" + MESSAGE_TTL_UL + "'");
		}
		
		NotificationMessageType messageType  = notification.getMessageType();
		List<NotificationText> text          = notification.getText();
		List<RichAudioUrl> richAudioUrl      = notification.getRichAudioUrl();
		Map<String, String> customAttributes = notification.getCustomAttributes();
		String richIconUrl                   = notification.getRichIconUrl();
		String responseObjectPath            = notification.getResponseObjectPath();
		
		String audioUrl = null;
		if (richAudioUrl != null && richAudioUrl.size() > 0) {
			audioUrl = richAudioUrl.get(0).getUrl();
		}
		
		logger.debug(TAG, "Sending message with message type: " + messageType + ", TTL: " + ttl + ", message: " + text.get(0).getText() + ", richIconUrl: '" + richIconUrl + "' RichAudioUrl: '" + audioUrl + "'");
		PayloadAdapter.sendPayload(deviceId, deviceName, appId, appName, messageType, text, customAttributes, ttl, richIconUrl, richAudioUrl, responseObjectPath);
	}//send
	
	/**
	 * @see com.iskoot.ioe.ns.NotificationSender#deleteLastMsg(com.iskoot.ioe.ns.NotificationMessageType)
	 */
	@Override
	public void deleteLastMsg(NotificationMessageType messageType) throws NotificationServiceException  {
		if(messageType == null ){
			throw new NotificationServiceException("MessageType parameter must be set");
		}
		Transport.getInstance().deleteLastMessage(messageType);
	}//deleteLastMsg

	/**
	 * Convert from UUID object into a byte array
	 * @param uuid
	 * @return byte array
	 */
    private byte[] uuidToByteArray(UUID uuid) {
    	long msUuid = uuid.getMostSignificantBits();
    	long lsUuid = uuid.getLeastSignificantBits();
    	byte[] byteArrayUuid = new byte[16];

    	for (int i = 0; i < 8; i++) {
    		byteArrayUuid[i] = (byte) (msUuid >>> 8 * (7 - i));
    	}
    	for (int i = 8; i < 16; i++) {
    		byteArrayUuid[i] = (byte) (lsUuid >>> 8 * (7 - i));
    	}

    	return byteArrayUuid;
    }//uuidToByteArray



}//NotificationSenderImpl
