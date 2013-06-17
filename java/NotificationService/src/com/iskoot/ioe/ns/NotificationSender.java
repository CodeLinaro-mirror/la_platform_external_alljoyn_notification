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

/**
 * An interface to be implemented by all the NotificationSender dependent classes
 */
public interface NotificationSender {
	
	/**
	 * Send a message
	 * @param messageType Notification message type
	 * @param text List of NotificationText objects
	 * @param ttl Time-To-Live in seconds for the notification message.
	 * @throws NotificationServiceException Thrown if bad arguments were given to the method call
	 */
	public void send(NotificationMessageType messageType, List<NotificationText> text, int ttl) throws NotificationServiceException;
		
	
	/**
	 * Send a message
	 * @param messageType Notification message type
	 * @param text List of NotificationText objects
	 * @param ttl Time-To-Live in seconds for the notification message.
	 * @param richIconUrl icon url
	 * @param richAudioUrl list of richAudioUrl objects
	 * @throws NotificationServiceException Thrown if bad arguments were given to the method call
	 */
	public void send(NotificationMessageType messageType, List<NotificationText> text, int ttl,  String richIconUrl) throws NotificationServiceException;
	
	/**
	 * Send a message
	 * @param messageType Notification message type
	 * @param text List of NotificationText objects
	 * @param ttl Time-To-Live in seconds for the notification message.
	 * @param richIconUrl icon url
	 * @param richAudioUrl list of richAudioUrl objects
	 * @throws NotificationServiceException Thrown if bad arguments were given to the method call
	 */
	public void send(NotificationMessageType messageType, List<NotificationText> text, int ttl, List<RichAudioUrl> richAudioUrl) throws NotificationServiceException;
	
	/**
	 * Send a message
	 * @param messageType Notification message type
	 * @param text List of NotificationText objects
	 * @param ttl Time-To-Live in seconds for the notification message.
	 * @param richIconUrl icon url
	 * @param richAudioUrl list of richAudioUrl objects
	 * @throws NotificationServiceException Thrown if bad arguments were given to the method call
	 */
	public void send(NotificationMessageType messageType, List<NotificationText> text, int ttl,  String richIconUrl, List<RichAudioUrl> richAudioUrl) throws NotificationServiceException;
	
	/**
	 * Send a message
	 * @param messageType Notification message type
	 * @param text List of NotificationText objects
	 * @param ttl Time-To-Live in seconds for the notification message.
	 * @param customAttributes Custom arguments that sender may send with the notification message
	 * @throws NotificationServiceException Thrown if bad arguments were given to the method call
	 */	
	public void send(NotificationMessageType messageType, List<NotificationText> text, int ttl, Map<String,String> customAttributes) throws NotificationServiceException;
	
	/**
	 * Send a message
	 * @param messageType Notification message type
	 * @param text List of NotificationText objects
	 * @param ttl Time-To-Live in seconds for the notification message.
	 * @param customAttributes Custom arguments that sender may send with the notification message
	 * @param richIconUrl icon url
	 * @param richAudioUrl list of richAudioUrl objects
	 * @throws NotificationServiceException Thrown if bad arguments were given to the method call
	 */	
	public void send(NotificationMessageType messageType, List<NotificationText> text, int ttl, Map<String,String> customAttributes, String richIconUrl, List<RichAudioUrl> richAudioUrl, String cpsOcjectPath) throws NotificationServiceException;
	
	/**
	 * Send a message
	 * @param messageType Notification message type
	 * @param text List of NotificationText objects
	 * @param ttl Time-To-Live in seconds for the notification message.
	 * @param customAttributes Custom arguments that sender may send with the notification message
	 * @param richIconUrl icon url
	 * @throws NotificationServiceException Thrown if bad arguments were given to the method call
	 */	
	public void send(NotificationMessageType messageType, List<NotificationText> text, int ttl, Map<String,String> customAttributes, String richIconUrl) throws NotificationServiceException;
	
	/**
	 * Send a message
	 * @param messageType Notification message type
	 * @param text List of NotificationText objects
	 * @param ttl Time-To-Live in seconds for the notification message.
	 * @param customAttributes Custom arguments that sender may send with the notification message
	 * @param richAudioUrl list of richAudioUrl objects
	 * @throws NotificationServiceException Thrown if bad arguments were given to the method call
	 */	
	public void send(NotificationMessageType messageType, List<NotificationText> text, int ttl, Map<String,String> customAttributes, List<RichAudioUrl> richAudioUrl) throws NotificationServiceException;
	
	
	
	/**
	 * Delete the last message by a given message type
	 * @param messageType
	 * @throws NotificationServiceException if message type was not defined
	 */
	public void deleteLastMsg(NotificationMessageType messageType) throws NotificationServiceException;
}//NotificationSender
