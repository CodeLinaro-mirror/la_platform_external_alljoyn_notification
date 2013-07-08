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

import java.util.UUID;

import org.alljoyn.bus.BusAttachment;
import org.alljoyn.ns.commons.GenericLogger;
import org.alljoyn.ns.commons.NativePlatform;
import org.alljoyn.ns.commons.NativePlatformFactory;
import org.alljoyn.ns.commons.NativePlatformFactoryException;


/**
 * The entry point of the Notification service <br>
 * The class is a singleton
 */
public class NotificationService  {
	private static final String TAG = "ioe" + NotificationService.class.getSimpleName();
	
	/**
	 * Initialize the class object
	 */
	private static final NotificationService SELF = new NotificationService();
	
	/**
	 * The version of the message signature
	 */
	public static final int VERSION = 1;
	
	/**
	 * Reference to transport object
	 */
	private Transport transport;
	
	/**
	 * Reference to native platform object
	 */
	private NativePlatform nativePlatform;
	
	/**
	 * Constructor
	 */
	private NotificationService() {}//constructor
	
	/**
	 * @return Returns the {@link NotificationService} object
	 */
	public static NotificationService getInstance() {
		return SELF;
	}//getInstance
	
	/**
	 * Establishes the notification sender service to later allow sending notifications 
	 * See {@link NotificationSender}
	 * @param bus The {@link BusAttachment} to be used by the service
	 * @param deviceId device Id
	 * @param deviceNAme device name
	 * @param appId App ID
	 * @param appName App name
	 * @return NotificationSender Object
	 * @throws NotificationServiceException if a malfunction occurred on building NotificationService
	 */
	public NotificationSender initSend(BusAttachment bus, String deviceId, String deviceName, UUID appId, String appName) throws NotificationServiceException {
		init();
		
		GenericLogger logger = nativePlatform.getNativeLogger();
		
		if ( appId == null ) {
			logger.error(TAG, "The appId must be set");
			throw new NotificationServiceException("appId must be set");
		}
		
		if ( appName == null || "".equals(appName) ) {
			logger.error(TAG, "The appName must be set");
			throw new NotificationServiceException("appName must be set");
		}	
		
		if ( deviceId == null || "".equals(deviceId) ) {
			logger.error(TAG, "The deviceId must be set");
			throw new NotificationServiceException("uniqueId must be set");
		}
		
		if ( deviceName == null || "".equals(deviceName) ) {
			logger.error(TAG, "The deviceName must be set");
			throw new NotificationServiceException("deviceName must be set");
		}	
			
		logger.debug(TAG, "Init Send invoked, calling Transport");
		transport.startSenderTransport(bus);
		
		logger.debug(TAG, "Creating and returning NotificationSender");
		return new NotificationSenderImpl(deviceId, deviceName,appId, appName);
	}//initSend

	/**
	 * Establishes the notification receiver service to later receive notifications. 
	 * See {@link NotificationReceiver}
	 * @param bus The {@link BusAttachment} to be used by the service
	 * @param receiver
	 * @throws NotificationServiceException if a malfunction occurred on building NotificationService
	 */
	public void initReceive(BusAttachment bus, NotificationReceiver receiver) throws NotificationServiceException {
		init();
		
		GenericLogger logger = nativePlatform.getNativeLogger();
		logger.debug(TAG, "Init Receive called, calling Transport");
		if ( receiver == null ) {
			throw new NotificationServiceException("NotificationReceiver interface should be implemented in order to receive notifications, received null pointer");
		}
		
		transport.setNotificationReceiver(receiver);
		transport.startReceiverTransport(bus);
	}//initReceive

	/**
	 * Set a logger Object to enable logging capabilities
	 * @param logger GenericLogger object 
	 * @throws NotificationServiceException Is thrown if failed to set a logger
	 */	
	public void setLogger(GenericLogger logger) throws NotificationServiceException {
		init();
		
		if ( logger == null ) {
			throw new NullPointerException("Provided logger is NULL");
		}
		nativePlatform.setNativeLogger(logger);
	}//setLogger

	/**
	 * Shutdown notification service
	 * @throws NotificationServiceException
	 */
	public void shutdown() throws NotificationServiceException {
		init();
		transport.shutdown();
	}//shutdown

	/**
	 * Stops notification sender service
	 * @throws NotificationServiceException Throws if the service wasn't started previously 
	 */
	public void shutdownSender() throws NotificationServiceException {
		init();
		transport.shutdownSender();
	}//stopSender

	/**
	 * Stops notification receiver service
	 * @throws NotificationServiceException Throws if the service wasn't started previously 
	 */
	public void shutdownReceiver() throws NotificationServiceException {
		init();
		transport.shutdownReceiver();
	}//stopReceiver

	//=========================================================//
	
	/**
	 * Initializes the {@link NotificationService} object
	 * @throws NotificationServiceException Is thrown if failed to initialized the object
	 */
	private void init() throws NotificationServiceException {
		if ( nativePlatform != null &&  transport != null ) {
			return;
		}
		
		try {
			nativePlatform       = NativePlatformFactory.getPlatformObject();
			GenericLogger logger = nativePlatform.getNativeLogger();
			logger.info(TAG,  "Notification Service created");
			transport = Transport.getInstance();
		} catch (NativePlatformFactoryException npfe) {
			throw new NotificationServiceException("Failed to create Notification Service: " + npfe.getMessage());			
		} catch (Exception e) {
			throw new NotificationServiceException("Failed to create Notification Service: General Error");
		}
	}//init
	
}//NotificationServiceImpl
