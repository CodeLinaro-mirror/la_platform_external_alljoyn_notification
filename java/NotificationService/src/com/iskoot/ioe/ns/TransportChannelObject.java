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

/* 
 * NotificationSenderImpl. Creates object of the NotificationSenderImpl class
 */

package com.iskoot.ioe.ns;

import java.util.Map;

import org.alljoyn.bus.BusAttachment;
import org.alljoyn.bus.SignalEmitter;
import org.alljoyn.bus.Status;
import org.alljoyn.bus.Variant;

import com.iskoot.ioe.ns.commons.GenericLogger;
import com.iskoot.ioe.ns.commons.NativePlatform;

/**
 * Utility class used to store and manage sending notification messages
 */

class TransportChannelObject {
	private static final String TAG = "ioe" + TransportChannelObject.class.getSimpleName();
	
	/**
	 * Notification message type
	 */
	private NotificationMessageType messageType;
	
	/**
	 * Signal emitter that generated the transportChannel
	 */
	private SignalEmitter emitter;
	
	/**
	 * NotificationTransport object that is registered on the bus
	 */
	private NotificationTransport transportObj;
	
	/**
	 * Reference to Native platform object  
	 */
	private NativePlatform nativePlatform;
	
	/**
	 * The serialId of the last sent message
	 */
	private Integer lastMsgSerialId;
	
	/**
	 * Constructor
	 * @param messageType
	 * @param busAttachment
	 * @throws NotificationServiceException
	 */
	public TransportChannelObject(NotificationMessageType messageType, BusAttachment busAttachment, NativePlatform nativePlatform) throws NotificationServiceException {
		this.messageType	 = messageType;
		this.nativePlatform  = nativePlatform;
		GenericLogger logger = nativePlatform.getNativeLogger();
		
		this.transportObj    = new NotificationTransportProducer();
		this.lastMsgSerialId = null;
		
		// Perform registerBusObject with a given messageType 		
		Status status = busAttachment.registerBusObject(transportObj, 
				                                        NotificationTransportProducer.getServicePath().get(messageType)
		);
		
		if (status != Status.OK) {
			logger.debug(TAG, "Failed to registerBusObject status: '" + status + "'");
			throw new NotificationServiceException("Failed to prepare sending channel");
		}
		
		//Initializing sessionless signal manager for sending signals later. 
		logger.debug(TAG,"Initializing signal emitter for sessionless signal, MessageType: '" + messageType + "'");
	    emitter = new SignalEmitter(transportObj, SignalEmitter.GlobalBroadcast.Off);
		emitter.setSessionlessFlag(true);
	}//Constructor
	
	/**
	 * Called when we need to send a signal
	 * @param protoVersion ProtoVersion SDK version
	 * @param msgId Notification Id the id of the sent signal
	 * @param messageType Message type id
	 * @param deviceId Device id
	 * @param deviceName Device name
	 * @param appId App id
	 * @param appName App name	 
	 * @param attributes All the notification metadata
	 * @param customAttributes The customAttributes
	 * @param text Array of texts to be sent
	 * @param ttl Notification message TTL
	 * @throws NotificationServiceException
	 */
	public void sendNotification(int protoVersion, int msgId, short messageType, String deviceId, String deviceName, byte[] appId, String appName, Map<Integer, Variant> attributes, Map<String, String> customAttributes, TransportNotificationText[] text, int ttl) throws NotificationServiceException {
		GenericLogger logger = nativePlatform.getNativeLogger();
		logger.debug(TAG, "Sending notification message for messageType: '" + messageType + "' notification id: '" + msgId + "', ttl: '" + ttl + "'");
		emitter.setTimeToLive(ttl);		   	    
		NotificationTransport transportChannel = emitter.getInterface(NotificationTransport.class);
		
		try {
			transportChannel.notify(protoVersion, msgId, messageType, deviceId, deviceName, appId, appName, attributes, customAttributes, text);
			lastMsgSerialId = emitter.getMessageContext().serial;
			logger.debug(TAG, "The message sent successfully messageType: '" + messageType + "' notification id: '" + msgId + "' SerialId: '" + lastMsgSerialId + "'");
		}
		catch (Exception e) {
			logger.error(TAG, "Failed to call notify to send notification");
			throw new NotificationServiceException("Failed to send notification", e);
		}
	}//sendNotification
 
	/**
	 * Called when we need to delete a signal	
	 */
	public void deleteNotification() {
		GenericLogger logger = nativePlatform.getNativeLogger();
		
		if ( lastMsgSerialId == null ) {
			logger.warn(TAG, "Unable to delete last message for  messageType: '" + messageType + "'. No message was previously sent from this object, lastMsgSerialId is NULL");
			return;
		}
		
		logger.debug(TAG, "Deleting last notification message for messageType: '" + messageType + "', MsgSerialId: '" + lastMsgSerialId + "'");
		
		Status status = emitter.cancelSessionlessSignal(lastMsgSerialId);
		if ( status == Status.OK ) {
			logger.debug(TAG, "The notification message deleted successfully, messageType: '" + messageType + "', MsgSerialId: '" + lastMsgSerialId + "'");
			lastMsgSerialId = null;
		}
		else {
			logger.warn(TAG, "Failed to delete last message for  messageType: '" + messageType + "'. Status: '" + status + "'");
		}
	}//deleteNotification
	
	/**
	 * Unregister bus object from AJ bus, 
	 * Set to null emitter, transportChannel, transportObj
	 */
	public void clean(BusAttachment busAttachment) {
		busAttachment.unregisterBusObject(transportObj);
		transportObj 		= null;
		emitter             = null;
	}//clean
	
}

